// ============================================
// 文件名：talker.cpp
// 功能：ROS2 组件化编程 —— Talker 节点实现
// 定时发布 Int32 消息到 "count" 话题，打印数据和内存地址
// 涉及知识点：组件化节点、UniquePtr 发布、进程内通信验证
// ============================================

// 【语法：#include <chrono>】
// 引入时间库
#include <chrono>

// 【语法：#include "learn_compose/talker.hpp"】
// 引入 Talker 节点的头文件
#include "learn_compose/talker.hpp"

namespace learn_compose {

using namespace std::chrono_literals;

// ==========================================
// 构造函数：创建发布者和定时器
// ==========================================
Talker::Talker(const rclcpp::NodeOptions &options) : Node("talker", options) {
  // 创建发布者，发布 Int32 消息到 "count" 话题
  pub_ = this->create_publisher<std_msgs::msg::Int32>("count", 10);

  // 定时器回调：每 1 秒发布一次消息
  auto callback = [&]() -> void {
    // 使用 UniquePtr（独占指针）创建消息
    //   - UniquePtr 表示消息的所有权唯一，发布后所有权转移给订阅者
    //   - 在进程内通信中，消息直接通过指针传递，无需拷贝
    //   - new std_msgs::msg::Int32()：在堆上创建消息对象
    std_msgs::msg::Int32::UniquePtr msg(new std_msgs::msg::Int32());
    msg->data = count_++;  // 递增计数器

    // 打印发布的数据和内存地址
    // reinterpret_cast<std::uintptr_t>(msg.get())：将指针地址转为整数打印
    RCLCPP_INFO(this->get_logger(), "发布数据:%d(0x%lX)", msg->data,
                reinterpret_cast<std::uintptr_t>(msg.get()));

    // 发布消息，使用 std::move 转移所有权
    //   - std::move：将左值转为右值引用，表示"我不再需要这个对象了"
    //   - 发布后 msg 变为空指针，不能再使用
    //   - 这是进程内通信的关键：通过移动而非拷贝传递数据
    pub_->publish(std::move(msg));
  };

  // 创建 1 秒定时器
  timer_ = this->create_wall_timer(1s, callback);
}
} // namespace  learn_compose


// ==========================================
// 【语法：RCLCPP_COMPONENTS_REGISTER_NODE —— 组件注册宏】
// 将 Talker 类注册为 ROS2 组件
// ==========================================
#include "rclcpp_components/register_node_macro.hpp"
RCLCPP_COMPONENTS_REGISTER_NODE(learn_compose::Talker)