// ============================================
// 文件名：listener.cpp
// 功能：ROS2 组件化编程 —— Listener 节点实现
// 订阅 "count" 话题，接收 Int32 消息并打印数据和内存地址
// 涉及知识点：组件化节点、UniquePtr、进程内通信验证
// ============================================

// 【语法：#include "learn_compose/listener.hpp"】
// 引入 Listener 节点的头文件（包含类声明）
#include "learn_compose/listener.hpp"

// 【语法：#include <chrono>】
// 引入时间库
#include <chrono>

// 【语法：namespace learn_compose】
// 命名空间，与功能包名对应
namespace learn_compose {

using namespace std::chrono_literals;

// ==========================================
// 构造函数：创建订阅者
// ==========================================
Listener::Listener(const rclcpp::NodeOptions &options)
    : Node("listener", options) {
  // 【语法：this->create_subscription<MsgType>(topic, qos, callback)】
  // 创建订阅者，订阅 "count" 话题
  //   - std_msgs::msg::Int32::UniquePtr：使用 UniquePtr（独占指针）接收消息
  //     UniquePtr 表示消息的所有权唯一，适合进程内通信场景
  //     与 SharedPtr 的区别：UniquePtr 不能被复制，只能被移动
  sub_ = this->create_subscription<std_msgs::msg::Int32>(
      "count", 10, [&](const std_msgs::msg::Int32::UniquePtr msg) {
        // 【语法：reinterpret_cast<std::uintptr_t>(msg.get())】
        // 将指针地址转换为整数，用于打印内存地址
        //   - msg.get()：获取 UniquePtr 的原始指针
        //   - reinterpret_cast：强制类型转换，将指针转为整数
        //   - 0x%lX：以十六进制长整型格式打印
        // 通过比较 Talker 和 Listener 打印的地址，可以验证进程内通信是否生效
        // 如果地址相同，说明没有发生数据拷贝（进程内通信生效）
        RCLCPP_INFO(this->get_logger(), "收到数据:%d(0x%lX)", msg->data,
                    reinterpret_cast<std::uintptr_t>(msg.get()));
      });
}
} // namespace  learn_compose


// ==========================================
// 【语法：RCLCPP_COMPONENTS_REGISTER_NODE —— 组件注册宏】
// 将 Listener 类注册为 ROS2 组件，使其可以通过组件容器动态加载
// 这样就不需要为每个节点单独编译可执行文件
// ==========================================
#include "rclcpp_components/register_node_macro.hpp"
RCLCPP_COMPONENTS_REGISTER_NODE(learn_compose::Listener)