// ============================================
// 文件名：turtle_control.cpp
// 功能：演示 ROS2 服务（Service）通信 —— 服务端（Server）+ 参数（Parameter）
// 在 chapt3 的海龟控制器基础上，增加了巡逻服务和动态参数功能
// 涉及知识点：Service Server、Parameter 声明/获取/回调、Publisher、Subscriber
// ============================================

// 【语法：#include "geometry_msgs/msg/twist.hpp"】
// 引入速度消息类型
#include "geometry_msgs/msg/twist.hpp"

// 【语法：#include "rclcpp/rclcpp.hpp"】
// 引入 ROS2 的 C++ 客户端库
#include "rclcpp/rclcpp.hpp"

// 【语法：#include "turtlesim/msg/pose.hpp"】
// 引入海龟位姿消息类型
#include "turtlesim/msg/pose.hpp"

// 【语法：#include "chapt4_interfaces/srv/patrol.hpp"】
// 引入自定义的 Patrol 服务消息类型
#include "chapt4_interfaces/srv/patrol.hpp"

// 【语法：using 别名 —— 简化类型名称】
using Patrol = chapt4_interfaces::srv::Patrol;

// 【语法：#include "rcl_interfaces/msg/set_parameters_result.hpp"】
// 引入参数设置结果消息类型，用于参数回调的返回值
#include "rcl_interfaces/msg/set_parameters_result.hpp"

using SetParametersResult = rcl_interfaces::msg::SetParametersResult;


// ==========================================
// 【语法：class TurtleController : public rclcpp::Node】
// TurtleController 类：海龟控制器 + 巡逻服务端 + 参数管理
// ==========================================
class TurtleController : public rclcpp::Node
{
public:
    TurtleController() : Node("turtle_controller")
    {
        // ==========================================
        // 1. 创建速度发布者
        // ==========================================
        velocity_publisher_ = this->create_publisher<geometry_msgs::msg::Twist>(
            "/turtle1/cmd_vel", 10);

        // ==========================================
        // 2. 创建位姿订阅者
        // ==========================================
        pose_subscription_ = this->create_subscription<turtlesim::msg::Pose>(
            "/turtle1/pose", 10,
            std::bind(&TurtleController::on_pose_received_, this, std::placeholders::_1));

        // ==========================================
        // 3. 创建巡逻服务端
        // ==========================================
        // 【语法：this->create_service<ServiceType>(service_name, callback)】
        // 创建服务端，监听 "patrol" 服务请求
        //   - Lambda 回调参数：
        //     request：客户端发来的请求（包含 target_x, target_y）
        //     response：服务端返回的响应（包含 result：SUCCESS/FAIL）
        patrol_server_ = this->create_service<Patrol>(
            "patrol",
            [&](const std::shared_ptr<Patrol::Request> request,
                std::shared_ptr<Patrol::Response> response) -> void {
              // 判断巡逻点是否在模拟器边界内（0~12）
              if ((0 < request->target_x && request->target_x < 12.0f)
               && (0 < request->target_y && request->target_y < 12.0f)) {
                // 合法目标点，更新目标位置
                target_x_ = request->target_x;
                target_y_ = request->target_y;
                response->result = Patrol::Response::SUCCESS;
              }else{
                // 非法目标点，返回失败
                response->result = Patrol::Response::FAIL;
              }
            });

        // ==========================================
        // 4. 声明和获取参数
        // ==========================================
        // 【语法：this->declare_parameter(name, default_value)】
        // 声明一个参数，如果用户没有通过命令行设置，则使用默认值
        this->declare_parameter("k", 1.0);
        this->declare_parameter("max_speed", 1.0);

        // 【语法：this->get_parameter(name, variable)】
        // 获取参数的值，存入变量
        this->get_parameter("k", k_);
        this->get_parameter("max_speed", max_speed_);

        // ==========================================
        // 5. 添加参数设置回调
        // ==========================================
        // 【语法：this->add_on_set_parameters_callback(callback)】
        // 当参数被动态修改时（如通过 ros2 param set 命令），自动调用此回调
        // 回调返回 SetParametersResult，表示参数修改是否成功
        parameters_callback_handle_ = this->add_on_set_parameters_callback(
            [&](const std::vector<rclcpp::Parameter> &params)
            -> SetParametersResult {
                // 遍历被修改的参数
                for (auto param : params) {
                    RCLCPP_INFO(this->get_logger(), "更新参数 %s 值为：%f",param.get_name().c_str(), param.as_double());
                    if (param.get_name() == "k") {
                        k_ = param.as_double();  // 更新比例系数
                    } else if (param.get_name() == "max_speed") {
                        max_speed_ = param.as_double();  // 更新最大速度
                    }
                }
                auto result = SetParametersResult();
                result.successful = true;  // 表示参数修改成功
                return result;
        });
    }

private:
    // ==========================================
    // on_pose_received_：位姿回调函数
    // ==========================================
    void on_pose_received_(const turtlesim::msg::Pose::SharedPtr pose) {
    auto message = geometry_msgs::msg::Twist();
    // 1.记录当前位置
    double current_x = pose->x;
    double current_y = pose->y;
    RCLCPP_INFO(this->get_logger(), "当前位置:(x=%f,y=%f)", current_x, current_y);

    // 2.计算距离目标的距离，与当前海龟朝向的角度差
    double distance =
        std::sqrt((target_x_ - current_x) * (target_x_ - current_x) +
                  (target_y_ - current_y) * (target_y_ - current_y));
    double angle =
        std::atan2(target_y_ - current_y, target_x_ - current_x) - pose->theta;

    // 3.控制策略：距离大于0.1继续运动，角度差大于0.2则原地旋转，否则直行
    if (distance > 0.1) {
      if(fabs(angle)>0.2)
      {
        message.angular.z = fabs(angle);
      }else{
        // 通过比例控制器计算输出速度
        message.linear.x = k_ * distance;

      }
    }

    // 4.限制最大值并发布消息
    if (message.linear.x > max_speed_) {
       message.linear.x = max_speed_;
    }
    velocity_publisher_->publish(message);
  }


private:
  // Patrol 类型服务共享指针
  rclcpp::Service<Patrol>::SharedPtr patrol_server_;

    rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr pose_subscription_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr velocity_publisher_;

    // 【语法：类内初始化 —— C++11 特性】
    double target_x_{1.0};  // 目标位置X,设置默认值1.0
    double target_y_{1.0};  // 目标位置Y,设置默认值1.0
    double k_{1.0};         // 比例系数，控制输出=误差*比例系数
    double max_speed_{3.0}; // 最大线速度，设置默认值3.0

  // 【语法：OnSetParametersCallbackHandle::SharedPtr】
  // 参数设置回调的句柄，必须作为成员变量保存，否则回调会被析构失效
  OnSetParametersCallbackHandle::SharedPtr parameters_callback_handle_;

};

// ==========================================
// main 函数
// ==========================================
int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<TurtleController>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}