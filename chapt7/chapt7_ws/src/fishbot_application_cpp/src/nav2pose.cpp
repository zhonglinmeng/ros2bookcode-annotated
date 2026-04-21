// ============================================
// 文件名：nav2pose.cpp（chapt7 版本）
// 功能：演示 ROS2 Action 通信 —— 导航动作客户端
// 向 Nav2 导航栈发送 NavigateToPose 目标，让机器人导航到指定位置
// 涉及知识点：rclcpp_action::Client、Action 回调（目标响应/反馈/结果）
// ============================================

// 【语法：#include <memory>】
// 引入 C++ 智能指针库
#include <memory>

// 【语法：#include "nav2_msgs/action/navigate_to_pose.hpp"】
// 导入导航动作消息的头文件
// NavigateToPose 动作包含：
//   - Goal：目标位姿（pose）
//   - Result：执行结果
//   - Feedback：执行反馈（如剩余距离）
#include "nav2_msgs/action/navigate_to_pose.hpp"

// 【语法：#include "rclcpp/rclcpp.hpp"】
// 导入 ROS 2 的 C++ 客户端库
#include "rclcpp/rclcpp.hpp"

// 【语法：#include "rclcpp_action/rclcpp_action.hpp"】
// 导入 ROS 2 的 C++ Action 客户端库
// Action 是 ROS2 的第三种通信方式（除 Topic 和 Service 外）
// 特点：支持长时间运行的任务，可以获取中间反馈，可以取消任务
#include "rclcpp_action/rclcpp_action.hpp"

// 【语法：using 别名 —— 简化类型名称】
using NavigationAction = nav2_msgs::action::NavigateToPose;

// ==========================================
// 【语法：class NavToPoseClient : public rclcpp::Node】
// NavToPoseClient 类：导航动作客户端
// ==========================================
class NavToPoseClient : public rclcpp::Node {
 public:
  // 【语法：using 类型别名 —— 在类内定义类型别名】
  // 简化冗长的模板类型
  using NavigationActionClient = rclcpp_action::Client<NavigationAction>;
  using NavigationActionGoalHandle =
      rclcpp_action::ClientGoalHandle<NavigationAction>;

  NavToPoseClient() : Node("nav_to_pose_client") {
    // 【语法：rclcpp_action::create_client<ActionType>(node, action_name)】
    // 创建 Action 客户端
    //   - "navigate_to_pose"：Action 名称，必须与服务端一致
    action_client_ = rclcpp_action::create_client<NavigationAction>(
        this, "navigate_to_pose");
  }

  // ==========================================
  // sendGoal：发送导航目标
  // ==========================================
  void sendGoal() {
    // 【语法：action_client_->wait_for_action_server(timeout)】
    // 等待 Action 服务端上线，等待时间为5秒
    while (!action_client_->wait_for_action_server(std::chrono::seconds(5))) {
      RCLCPP_INFO(get_logger(), "等待Action服务上线。");
    }

    // 设置导航目标点
    auto goal_msg = NavigationAction::Goal();
    goal_msg.pose.header.frame_id = "map";  // 目标点的坐标系为地图坐标系
    goal_msg.pose.pose.position.x = 2.0f;   // 目标点的x坐标为2.0
    goal_msg.pose.pose.position.y = 2.0f;   // 目标点的y坐标为2.0

    // 【语法：SendGoalOptions —— Action 请求选项】
    // 包含三个回调函数，分别处理目标响应、执行反馈和最终结果
    auto send_goal_options =
        rclcpp_action::Client<NavigationAction>::SendGoalOptions();

    // 【目标响应回调】
    // 服务端决定是否接受目标时触发
    //   - goal_handle：非空表示目标被接受，空表示被拒绝
    send_goal_options.goal_response_callback =
        [this](NavigationActionGoalHandle::SharedPtr goal_handle) {
          if (goal_handle) {
            RCLCPP_INFO(get_logger(), "目标点已被服务器接收");
          }
        };

    // 【执行反馈回调】
    // 导航过程中周期性触发，提供任务执行进度
    //   - goal_handle：目标句柄
    //   - feedback：反馈信息，包含 distance_remaining（剩余距离）
    //   - (void)goal_handle：避免 "unused parameter" 编译警告的技巧
    send_goal_options.feedback_callback =
        [this](
            NavigationActionGoalHandle::SharedPtr goal_handle,
            const std::shared_ptr<const NavigationAction::Feedback> feedback) {
          (void)goal_handle;  // 假装调用，避免 warning: unused
          RCLCPP_INFO(this->get_logger(), "反馈剩余距离:%f",
                      feedback->distance_remaining);
        };

    // 【执行结果回调】
    // 导航任务完成（成功/失败/取消）时触发
    //   - result.code：结果状态码（SUCCEEDED、ABORTED、CANCELED 等）
    send_goal_options.result_callback =
        [this](const NavigationActionGoalHandle::WrappedResult& result) {
          if (result.code == rclcpp_action::ResultCode::SUCCEEDED) {
            RCLCPP_INFO(this->get_logger(), "处理成功！");
          }
        };

    // 【语法：action_client_->async_send_goal(goal, options)】
    // 异步发送导航目标，不会阻塞
    action_client_->async_send_goal(goal_msg, send_goal_options);
  }

  NavigationActionClient::SharedPtr action_client_;  // Action 客户端
};

// ==========================================
// main 函数
// ==========================================
int main(int argc, char** argv) {
  rclcpp::init(argc, argv);
  auto node = std::make_shared<NavToPoseClient>();
  node->sendGoal();  // 发送导航目标
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}