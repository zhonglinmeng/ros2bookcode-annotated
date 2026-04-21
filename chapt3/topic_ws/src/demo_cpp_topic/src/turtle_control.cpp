// ============================================
// 文件名：turtle_control.cpp
// 功能：演示 ROS2 话题（Topic）通信 —— 发布者 + 订阅者
// 订阅海龟的位置信息，根据位置计算控制指令，让海龟向目标点移动
// 涉及知识点：Publisher、Subscriber、回调函数、比例控制器
// ============================================

// 【语法：#include "geometry_msgs/msg/twist.hpp"】
// 引入速度消息类型，用于发布速度控制指令
#include "geometry_msgs/msg/twist.hpp"

// 【语法：#include "rclcpp/rclcpp.hpp"】
// 引入 ROS2 的 C++ 客户端库
#include "rclcpp/rclcpp.hpp"

// 【语法：#include "turtlesim/msg/pose.hpp"】
// 引入海龟位姿消息类型，turtlesim::msg::Pose 包含海龟的 x, y, theta 等信息
#include "turtlesim/msg/pose.hpp"

// ==========================================
// 【语法：class TurtleController : public rclcpp::Node】
// TurtleController 类：订阅海龟位置，计算并发布速度指令
// 实现了一个简单的比例控制器（P控制器），让海龟向目标点移动
// ==========================================
class TurtleController : public rclcpp::Node
{
public:
    // ==========================================
    // 构造函数：创建发布者和订阅者
    // ==========================================
    TurtleController() : Node("turtle_controller")
    {
        // 【语法：this->create_publisher<MsgType>(topic, qos)】
        // 创建速度发布者，向 /turtle1/cmd_vel 话题发布速度指令
        velocity_publisher_ = this->create_publisher<geometry_msgs::msg::Twist>(
            "/turtle1/cmd_vel", 10);

        // 【语法：this->create_subscription<MsgType>(topic, qos, callback)】
        // 创建位姿订阅者，订阅 /turtle1/pose 话题
        //   - std::bind：把成员函数 on_pose_received_ 绑定到 this 对象
        //   - std::placeholders::_1：占位符，表示回调的第一个参数（消息）
        pose_subscription_ = this->create_subscription<turtlesim::msg::Pose>(
            "/turtle1/pose", 10,
            std::bind(&TurtleController::on_pose_received_, this, std::placeholders::_1));
    }

private:
    // ==========================================
    // on_pose_received_：位姿回调函数，收到海龟位置时触发
    // 参数：pose —— 海龟当前位姿的共享指针
    // ==========================================
    void on_pose_received_(const turtlesim::msg::Pose::SharedPtr pose) {
    // 创建速度指令消息
    auto message = geometry_msgs::msg::Twist();

    // 1.记录当前位置
    double current_x = pose->x;
    double current_y = pose->y;
    RCLCPP_INFO(this->get_logger(), "当前位置:(x=%f,y=%f)", current_x, current_y);

    // 2.计算距离目标的距离，与当前海龟朝向的角度差
    // 【语法：std::sqrt —— 平方根函数】
    // 计算当前位置到目标点的欧几里得距离
    double distance =
        std::sqrt((target_x_ - current_x) * (target_x_ - current_x) +
                  (target_y_ - current_y) * (target_y_ - current_y));

    // 【语法：std::atan2(y, x) —— 反正切函数】
    // 计算从当前位置指向目标点的角度（弧度），范围 [-π, π]
    // 减去 pose->theta 得到角度差（当前朝向与目标方向的偏差）
    double angle =
        std::atan2(target_y_ - current_y, target_x_ - current_x) - pose->theta;

    // 3.控制策略：距离大于0.1继续运动，角度差大于0.2则原地旋转，否则直行
    if (distance > 0.1) {
      if(fabs(angle)>0.2)
      {
        // 角度差太大，先原地旋转对准目标
        // fabs()：求浮点数绝对值
        message.angular.z = fabs(angle);
      }else{
        // 角度差较小，直行
        // 通过比例控制器计算输出速度：速度 = 比例系数 × 距离
        // 距离越远速度越快，距离越近速度越慢，实现平滑趋近
        message.linear.x = k_ * distance;

      }
    }

    // 4.限制最大值并发布消息
    // 防止速度过大导致海龟冲过目标点
    if (message.linear.x > max_speed_) {
       message.linear.x = max_speed_;
    }
    velocity_publisher_->publish(message);
  }


private:
    // 【语法：ROS2 成员变量命名约定 —— 末尾加下划线 _】
    rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr pose_subscription_;  // 位姿订阅者
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr velocity_publisher_;  // 速度发布者

    // 【语法：类内初始化 —— C++11 特性】
    // 在声明成员变量时直接赋默认值，构造函数中未赋值时使用默认值
    double target_x_{1.0};  // 目标位置X,设置默认值1.0
    double target_y_{1.0};  // 目标位置Y,设置默认值1.0
    double k_{1.0};         // 比例系数，控制输出=误差*比例系数
    double max_speed_{3.0}; // 最大线速度，设置默认值3.0
};

// ==========================================
// main 函数：创建节点并运行
// ==========================================
int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<TurtleController>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}