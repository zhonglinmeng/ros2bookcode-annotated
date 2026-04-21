// ============================================
// 文件名：shm_pub.cpp
// 功能：演示 ROS2 Loaned Message（租借消息）机制
// 通过向 DDS 中间件"租借"内存来发布消息，避免额外的内存拷贝
// 涉及知识点：borrow_loaned_message、零拷贝发布
// ============================================

// 【语法：#include "rclcpp/loaned_message.hpp"】
// 引入租借消息的头文件，提供 LoanedMessage 类
// Loaned Message 允许直接在 DDS 的内存池中创建消息，实现零拷贝通信
#include "rclcpp/loaned_message.hpp"

// 【语法：#include "rclcpp/rclcpp.hpp"】
// 引入 ROS2 的 C++ 客户端库
#include "rclcpp/rclcpp.hpp"

// 【语法：#include "std_msgs/msg/int32.hpp"】
// 引入 Int32 消息类型
#include "std_msgs/msg/int32.hpp"

// ==========================================
// 【语法：class LoanedMessagePublisher : public rclcpp::Node】
// LoanedMessagePublisher 类：使用租借消息机制发布数据
// ==========================================
class LoanedMessagePublisher : public rclcpp::Node {
public:
  LoanedMessagePublisher() : Node("loaned_message_publisher") {
    // 创建发布者
    publisher_ =
        this->create_publisher<std_msgs::msg::Int32>("loaned_int_topic", 10);

    // 创建 1 秒定时器
    timer_ = this->create_wall_timer(std::chrono::seconds(1), [&]() {
      // 1.租借消息：从 DDS 中间件的内存池中租借一块内存
      // 【语法：publisher_->borrow_loaned_message()】
      // 返回 LoanedMessage 对象，包含一块预分配的内存
      // 好处：消息直接在 DDS 的内存中创建，发布时无需拷贝
      auto message = publisher_->borrow_loaned_message();

      // 2.放入数据：通过 message.get() 获取消息的引用并赋值
      message.get().data = count_++;
      RCLCPP_INFO(this->get_logger(), "发布数据:%d", message.get().data);

      // 3.发布数据：使用 std::move 转移租借消息的所有权
      // 发布后 DDS 直接使用这块内存发送数据，无需额外拷贝
      publisher_->publish(std::move(message));
    });
  }

private:
  rclcpp::Publisher<std_msgs::msg::Int32>::SharedPtr publisher_;  // 发布者
  rclcpp::TimerBase::SharedPtr timer_;  // 定时器
  int32_t count_{0};  // 计数器，类内初始化为 0
};

// ==========================================
// main 函数
// ==========================================
int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  auto node = std::make_shared<LoanedMessagePublisher>();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}