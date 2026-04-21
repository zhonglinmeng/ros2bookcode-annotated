// ============================================
// 文件名：turtle_circle.cpp
// 功能：演示 ROS2 话题（Topic）通信 —— 发布者（Publisher）
// 让海龟仿真器中的海龟做圆周运动：通过定时器周期性发布速度指令
// 涉及知识点：自定义节点类、Publisher、Timer、std::bind
// ============================================

// 【语法：#include "rclcpp/rclcpp.hpp"】
// 引入 ROS2 的 C++ 客户端库
#include "rclcpp/rclcpp.hpp"

// 【语法：#include "geometry_msgs/msg/twist.hpp"】
// 引入速度消息类型，geometry_msgs::msg::Twist 包含线速度和角速度
//   - linear.x/y/z：线速度（前进方向）
//   - angular.x/y/z：角速度（旋转方向）
#include "geometry_msgs/msg/twist.hpp"

// 【语法：#include <chrono>】
// 引入 C++ 时间库，用于定时器的时间间隔设置
#include <chrono>

// 【语法：using namespace std::chrono_literals】
// 使用时间单位的字面量，可以在代码中直接写 1000ms、1s 等
//   - 1000ms → std::chrono::milliseconds(1000)
//   - 1s → std::chrono::seconds(1)
using namespace std::chrono_literals;

// ==========================================
// 【语法：class TurtleCircle : public rclcpp::Node】
// TurtleCircle 类：继承自 rclcpp::Node，让海龟做圆周运动
// ==========================================
class TurtleCircle : public rclcpp::Node
{
private:
  // 【语法：rclcpp::TimerBase::SharedPtr —— 定时器智能指针】
  // ROS2 的定时器，按指定间隔周期性调用回调函数
  rclcpp::TimerBase::SharedPtr timer_;

  // 【语法：rclcpp::Publisher<MsgType>::SharedPtr —— 发布者智能指针】
  // ROS2 的发布者，用于向话题发布消息
  // 模板参数 geometry_msgs::msg::Twist 指定消息类型
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;

public:
  // ==========================================
  // 构造函数：初始化发布者和定时器
  // ==========================================
  // 【语法：explicit —— 禁止隐式转换】
  // 防止编译器把 string 隐式转换成 TurtleCircle 对象
  explicit TurtleCircle(const std::string& node_name) : Node(node_name)
  {
  	// 【语法：this->create_publisher<MsgType>(topic_name, qos)】
  	// 创建一个发布者
  	//   - <geometry_msgs::msg::Twist>：消息类型
  	//   - "/turtle1/cmd_vel"：话题名称（海龟仿真器的速度控制话题）
  	//   - 10：QoS 队列深度，保留最近的 10 条消息
    publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);

    // 【语法：this->create_wall_timer(period, callback)】
    // 创建一个定时器，每隔 period 调用一次 callback
    //   - 1000ms：每 1000 毫秒（1秒）调用一次
    //   - std::bind(&TurtleCircle::timer_callback, this)：
    //     把成员函数 timer_callback 绑定到 this 对象，作为回调
    timer_ = this->create_wall_timer(1000ms, std::bind(&TurtleCircle::timer_callback, this));
  }

private:
  // ==========================================
  // timer_callback：定时器回调函数，每次定时器触发时执行
  // ==========================================
  void timer_callback()
  {
    // 创建一条 Twist 消息
    auto msg = geometry_msgs::msg::Twist();

    // 设置线速度（前进方向）为 1.0 m/s
    // linear.x > 0 表示前进，< 0 表示后退
    msg.linear.x = 1.0;

    // 设置角速度（绕 Z 轴旋转）为 0.5 rad/s
    // angular.z > 0 表示逆时针旋转，< 0 表示顺时针旋转
    // 线速度 + 角速度组合 = 圆周运动
    msg.angular.z = 0.5;

    // 【语法：publisher_->publish(msg)】
    // 发布消息到话题，所有订阅了该话题的节点都会收到
    publisher_->publish(msg);
  }

};

// ==========================================
// main 函数：创建节点并运行
// ==========================================
int main(int argc, char *argv[])
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<TurtleCircle>("turtle_square");
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}