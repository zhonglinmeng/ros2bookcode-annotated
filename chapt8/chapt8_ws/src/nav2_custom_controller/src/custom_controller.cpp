// ============================================
// 文件名：custom_controller.cpp
// 功能：Nav2 自定义控制器插件 —— 实现简单的角度对齐+直行控制策略
// 继承 nav2_core::Controller 接口，作为 Nav2 导航栈的局部路径规划器
// 涉及知识点：Nav2 插件机制、LifecycleNode、pluginlib
// ============================================

// 【语法：#include "nav2_custom_controller/custom_controller.hpp"】
// 引入自定义控制器的头文件（包含类声明）
#include "nav2_custom_controller/custom_controller.hpp"

// 【语法：#include "nav2_core/exceptions.hpp"】
// 引入 Nav2 核心异常类，用于抛出规划/控制异常
#include "nav2_core/exceptions.hpp"

// 【语法：#include "nav2_util/geometry_utils.hpp"】
// 引入 Nav2 几何工具库，提供欧几里得距离计算等函数
#include "nav2_util/geometry_utils.hpp"

// 【语法：#include "nav2_util/node_utils.hpp"】
// 引入 Nav2 节点工具库，提供参数声明辅助函数
#include "nav2_util/node_utils.hpp"

#include <algorithm>
#include <chrono>
#include <iostream>
#include <memory>
#include <string>
#include <thread>
namespace nav2_custom_controller {

// configure：插件配置函数（生命周期：配置阶段）
// 参数：
//   - parent：生命周期节点的弱指针（WeakPtr，避免循环引用）
//   - name：插件名称
//   - tf：TF 缓冲区共享指针
//   - costmap_ros：代价地图共享指针
// Nav2 插件必须实现此函数
void CustomController::configure(
    const rclcpp_lifecycle::LifecycleNode::WeakPtr &parent, std::string name,
    std::shared_ptr<tf2_ros::Buffer> tf,
    std::shared_ptr<nav2_costmap_2d::Costmap2DROS> costmap_ros) {
  // 将 WeakPtr（弱指针）提升为 SharedPtr（共享指针）
  // 弱指针不能直接使用，必须先 lock() 获取共享指针
  // 如果原对象已被销毁，lock() 返回空指针
  node_ = parent.lock();
  costmap_ros_ = costmap_ros;
  tf_ = tf;
  plugin_name_ = name;

  // 声明参数（如果尚未声明），避免重复声明导致异常
  //   - node_：节点指针
  //   - plugin_name_ + ".max_linear_speed"：参数名（带插件前缀）
  //   - rclcpp::ParameterValue(0.1)：默认值 0.1 m/s
  nav2_util::declare_parameter_if_not_declared(
      node_, plugin_name_ + ".max_linear_speed", rclcpp::ParameterValue(0.1));
  node_->get_parameter(plugin_name_ + ".max_linear_speed", max_linear_speed_);

  nav2_util::declare_parameter_if_not_declared(
      node_, plugin_name_ + ".max_angular_speed", rclcpp::ParameterValue(1.0));
  node_->get_parameter(plugin_name_ + ".max_angular_speed", max_angular_speed_);
}

// cleanup/activate/deactivate：生命周期管理函数
void CustomController::cleanup() {
  RCLCPP_INFO(node_->get_logger(),
              "清理控制器：%s 类型为 nav2_custom_controller::CustomController",
              plugin_name_.c_str());
}

void CustomController::activate() {
  RCLCPP_INFO(node_->get_logger(),
              "激活控制器：%s 类型为 nav2_custom_controller::CustomController",
              plugin_name_.c_str());
}

void CustomController::deactivate() {
  RCLCPP_INFO(node_->get_logger(),
              "停用控制器：%s 类型为 nav2_custom_controller::CustomController",
              plugin_name_.c_str());
}

// computeVelocityCommands：核心函数 —— 计算速度指令
// Nav2 控制器的核心：根据当前位姿和全局路径，计算输出速度
// 参数：
//   - pose：机器人当前位姿
//   - velocity：当前速度（未使用）
//   - goal_checker：目标检查器（未使用）
// 返回：TwistStamped 速度指令
geometry_msgs::msg::TwistStamped CustomController::computeVelocityCommands(
    const geometry_msgs::msg::PoseStamped &pose,
    const geometry_msgs::msg::Twist &, nav2_core::GoalChecker *) {
    // 1. 检查路径是否为空
  if (global_plan_.poses.empty()) {
    throw nav2_core::PlannerException("收到长度为零的路径");
  }

  // 2.将机器人当前姿态转换到全局计划坐标系中
  geometry_msgs::msg::PoseStamped pose_in_globalframe;
  if (!nav2_util::transformPoseInTargetFrame(
          pose, pose_in_globalframe, *tf_, global_plan_.header.frame_id, 0.1)) {
    throw nav2_core::PlannerException("无法将机器人姿态转换为全局计划的坐标系");
  }

  // 3.获取最近的目标点和计算角度差
  auto target_pose = getNearestTargetPose(pose_in_globalframe);
  auto angle_diff = calculateAngleDifference(pose_in_globalframe, target_pose);

  // 4.根据角度差计算线速度和角速度
  geometry_msgs::msg::TwistStamped cmd_vel;
  cmd_vel.header.frame_id = pose_in_globalframe.header.frame_id;
  cmd_vel.header.stamp = node_->get_clock()->now();

  // 控制策略：角度差大于阈值则原地旋转，否则直行
  // M_PI/10.0 ≈ 18°，角度差大于 18° 时原地旋转
  if (fabs(angle_diff) > M_PI/10.0) {
    cmd_vel.twist.linear.x = .0;
    // fabs(angle_diff)/angle_diff：获取角度差的符号（+1 或 -1）
    // 乘以 max_angular_speed_ 保证以最大角速度旋转
    cmd_vel.twist.angular.z = fabs(angle_diff) / angle_diff * max_angular_speed_;
  } else {
    cmd_vel.twist.linear.x = max_linear_speed_;
    cmd_vel.twist.angular.z = .0;
  }
  RCLCPP_INFO(node_->get_logger(), "控制器：%s 发送速度(%f,%f)",
              plugin_name_.c_str(), cmd_vel.twist.linear.x,
              cmd_vel.twist.angular.z);
  return cmd_vel;
}

// setSpeedLimit：设置速度限制（接口要求，未实现）
void CustomController::setSpeedLimit(const double &speed_limit,
                                     const bool &percentage) {
  (void)percentage;  // 避免 unused warning
  (void)speed_limit;
}

// setPlan：接收全局路径
void CustomController::setPlan(const nav_msgs::msg::Path &path) {
  global_plan_ = path;
}

// getNearestTargetPose：获取路径中距离当前点最近的目标点
geometry_msgs::msg::PoseStamped CustomController::getNearestTargetPose(
    const geometry_msgs::msg::PoseStamped &current_pose) {
   // 1.遍历路径获取路径中距离当前点最近的索引
  using nav2_util::geometry_utils::euclidean_distance;
  int nearest_pose_index = 0;
  double min_dist = euclidean_distance(current_pose, global_plan_.poses.at(0));
  for (unsigned int i = 1; i < global_plan_.poses.size(); i++) {
    double dist = euclidean_distance(current_pose, global_plan_.poses.at(i));
    if (dist < min_dist) {
      nearest_pose_index = i;
      min_dist = dist;
    }
  }
  // 2.从路径中擦除头部到最近点的路径（已经走过的路径不再需要）
  global_plan_.poses.erase(std::begin(global_plan_.poses),
                           std::begin(global_plan_.poses) + nearest_pose_index);
  // 3.如果只有一个点则直接返回，否则返回最近点的下一个点（前进方向）
  if (global_plan_.poses.size() == 1) {
    return global_plan_.poses.at(0);
  }
  return global_plan_.poses.at(1);
  return current_pose;
}

// calculateAngleDifference：计算当前朝向与目标方向的角度差
double CustomController::calculateAngleDifference(
    const geometry_msgs::msg::PoseStamped &current_pose,
    const geometry_msgs::msg::PoseStamped &target_pose) {
 // 计算当前姿态与目标姿态之间的角度差
  // 1. 获取当前朝向（从四元数提取偏航角）
  float current_robot_yaw = tf2::getYaw(current_pose.pose.orientation);
  // 2.获取目标点朝向（从当前位置指向目标点的角度）
  float target_angle =
      std::atan2(target_pose.pose.position.y - current_pose.pose.position.y,
                 target_pose.pose.position.x - current_pose.pose.position.x);
  // 3.计算角度差，并归一化到 [-π, π] 范围内
  double angle_diff = target_angle - current_robot_yaw;
  if (angle_diff < -M_PI) {
    angle_diff += 2.0 * M_PI;
  } else if (angle_diff > M_PI) {
    angle_diff -= 2.0 * M_PI;
  }
  return angle_diff;
}
} // namespace nav2_custom_controller

// PLUGINLIB_EXPORT_CLASS：将 CustomController 类注册为 nav2_core::Controller 类型的插件
// 这样 Nav2 就可以通过 pluginlib 动态加载这个控制器
#include "pluginlib/class_list_macros.hpp"
PLUGINLIB_EXPORT_CLASS(nav2_custom_controller::CustomController,nav2_core::Controller)