// ============================================
// 文件名：learn_executor.cpp
// 功能：演示 ROS2 执行器（Executor）和回调组（Callback Group）
// 展示单线程/多线程执行器的区别，以及互斥回调组的作用
// 涉及知识点：MultiThreadedExecutor、CallbackGroup、线程安全
// ============================================

// 【语法：#include "example_interfaces/srv/add_two_ints.hpp"】
// 引入 AddTwoInts 服务消息类型
//   - Request：包含 a, b 两个 int64
//   - Response：包含 sum（a + b 的结果）
#include "example_interfaces/srv/add_two_ints.hpp"

// 【语法：#include "rclcpp/rclcpp.hpp"】
// 引入 ROS2 的 C++ 客户端库
#include "rclcpp/rclcpp.hpp"

// 【语法：#include "std_msgs/msg/string.hpp"】
// 引入 String 消息类型
#include "std_msgs/msg/string.hpp"

// 【语法：#include <sstream>】
// 引入字符串流库，用于拼接字符串
#include <sstream>

// ==========================================
// 【语法：class LearnExecutorNode : public rclcpp::Node】
// LearnExecutorNode 类：同时包含话题发布和服务端
// 用于演示执行器如何调度不同类型的回调
// ==========================================
class LearnExecutorNode : public rclcpp::Node {
public:
  LearnExecutorNode() : Node("learn_executor") {
    // 创建字符串话题发布者
    publisher_ =
        this->create_publisher<std_msgs::msg::String>("string_topic", 10);

    // 创建 1 秒定时器，定时发布话题消息
    timer_ = this->create_wall_timer(
        std::chrono::seconds(1),
        std::bind(&LearnExecutorNode::timer_callback, this));

    // ==========================================
    // 【核心语法：回调组（Callback Group）】
    // ==========================================
    // 【语法：this->create_callback_group(CallbackGroupType)】
    // 创建回调组，控制回调的执行方式
    //   - MutuallyExclusive：互斥回调组，组内的回调不能并发执行
    //   - Reentrant：可重入回调组，组内的回调可以并发执行
    //
    // 为什么需要回调组？
    //   - 单线程执行器：所有回调顺序执行，不存在并发问题
    //   - 多线程执行器：不同回调可能在不同线程中并发执行
    //     如果服务回调耗时很长（如 sleep 10秒），会阻塞同组的其他回调
    //     通过将服务放在独立的互斥回调组中，可以避免阻塞定时器回调
    service_callback_group_ = this->create_callback_group(
        rclcpp::CallbackGroupType::MutuallyExclusive);

    // 创建服务端
    // 【语法：rmw_qos_profile_services_default】
    // 服务的默认 QoS 配置
    // 最后一个参数 service_callback_group_：将服务放入独立的回调组
    service_ = this->create_service<example_interfaces::srv::AddTwoInts>(
        "add_two_ints",
        std::bind(&LearnExecutorNode::add_two_ints_callback, this,
                  std::placeholders::_1, std::placeholders::_2),
        rmw_qos_profile_services_default, service_callback_group_);
  }

private:
  // ==========================================
  // timer_callback：定时器回调，发布话题消息
  // ==========================================
  void timer_callback() {
    auto msg = std_msgs::msg::String();
    msg.data = "话题发布：" + thread_info();
    RCLCPP_INFO(this->get_logger(), msg.data.c_str());
    publisher_->publish(msg);
  }

  // ==========================================
  // thread_info：获取当前线程信息（用于调试多线程）
  // ==========================================
  std::string thread_info() {
    std::ostringstream thread_str;
    // 【语法：std::this_thread::get_id()】
    // 获取当前线程的 ID，用于验证回调在哪个线程中执行
    thread_str << "线程ID：" << std::this_thread::get_id();
    return thread_str.str();
  }

  // ==========================================
  // add_two_ints_callback：服务回调，模拟耗时操作
  // ==========================================
  void add_two_ints_callback(
      const std::shared_ptr<example_interfaces::srv::AddTwoInts::Request>
          request,
      std::shared_ptr<example_interfaces::srv::AddTwoInts::Response> response) {
    RCLCPP_INFO(this->get_logger(), "服务开始处理：%s", thread_info().c_str());

    // 【语法：std::this_thread::sleep_for(duration)】
    // 模拟耗时操作：休眠 10 秒
    // 在单线程执行器中，这会阻塞所有其他回调（包括定时器）
    // 在多线程执行器中，定时器回调可以在另一个线程中继续执行
    std::this_thread::sleep_for(std::chrono::seconds(10));

    response->sum = request->a + request->b;
    RCLCPP_INFO(this->get_logger(), "服务处理完成：%s", thread_info().c_str());
  }

  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;  // 话题发布者
  rclcpp::TimerBase::SharedPtr timer_;  // 定时器
  rclcpp::Service<example_interfaces::srv::AddTwoInts>::SharedPtr service_;  // 服务端
  rclcpp::CallbackGroup::SharedPtr service_callback_group_;  // 服务的回调组
};

// ==========================================
// main 函数：选择执行器
// ==========================================
int main(int argc, char *argv[]) {
  rclcpp::init(argc, argv);
  auto node = std::make_shared<LearnExecutorNode>();

  // 【语法：rclcpp::executors::MultiThreadedExecutor】
  // 多线程执行器：不同回调组的回调可以在不同线程中并发执行
  // 如果使用 SingleThreadedExecutor，服务回调的 sleep(10s) 会阻塞定时器回调
  // 使用 MultiThreadedExecutor + 独立回调组，两者可以并发执行
//   auto executor = rclcpp::executors::SingleThreadedExecutor();
  auto executor = rclcpp::executors::MultiThreadedExecutor();

  executor.add_node(node);
  executor.spin();
  rclcpp::shutdown();
  return 0;
}