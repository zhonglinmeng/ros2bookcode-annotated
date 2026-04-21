// ============================================
// 文件名：odom2tf.cpp
// 功能：将里程计（Odometry）话题消息转换为 TF 坐标变换
// 订阅 odom 话题，提取位姿信息，发布 odom → base_link 的坐标变换
// 这是真机中常用的桥接节点：将底盘驱动的里程计数据接入 TF 系统
// ============================================

// 【语法：#include <rclcpp/rclcpp.hpp>】
// 引入 ROS2 的 C++ 客户端库
#include <rclcpp/rclcpp.hpp>

// 【语法：#include <tf2/utils.h>】
// 提供 tf2 工具函数
#include <tf2/utils.h>

// 【语法：#include <tf2_ros/transform_broadcaster.h>】
// 提供 TF 广播器类
#include <tf2_ros/transform_broadcaster.h>

// 【语法：#include <geometry_msgs/msg/transform_stamped.hpp>】
// 提供坐标变换消息类型
#include <geometry_msgs/msg/transform_stamped.hpp>

// 【语法：#include <nav_msgs/msg/odometry.hpp>】
// 提供里程计消息类型
// nav_msgs::msg::Odometry 包含：
//   - header：时间戳和坐标系
//   - child_frame_id：子坐标系
//   - pose：位姿（位置 + 四元数旋转）
//   - twist：速度（线速度 + 角速度）
#include <nav_msgs/msg/odometry.hpp>

// ==========================================
// 【语法：class OdomTopic2TF : public rclcpp::Node】
// OdomTopic2TF 类：订阅 odom 话题，发布 TF 变换
// ==========================================
class OdomTopic2TF : public rclcpp::Node {
public:
  OdomTopic2TF(std::string name) : Node(name) {
    // 创建 odom 话题订阅者
    // 【语法：rclcpp::SensorDataQoS()】
    // 传感器数据的 QoS 预设配置：
    //   - 可靠性：BEST_EFFORT（尽力传输，可能丢包但延迟低）
    //   - 持久性：VOLATILE（不保留历史消息）
    //   - 适合传感器数据等实时性要求高的场景
    odom_subscribe_ = this->create_subscription<nav_msgs::msg::Odometry>(
        "odom", rclcpp::SensorDataQoS(),
        std::bind(&OdomTopic2TF::odom_callback_, this, std::placeholders::_1));

    // 创建 TF 广播器
    // 【语法：std::make_unique】
    // 创建 unique_ptr（独占智能指针），确保广播器只有一个拥有者
    tf_broadcaster_ = std::make_unique<tf2_ros::TransformBroadcaster>(this);
  }

private:
  rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_subscribe_;
  std::unique_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;

  // ==========================================
  // odom_callback_：里程计回调函数
  // ==========================================
  // 收到 Odometry 消息后，提取位姿信息并发布 TF 变换
  void odom_callback_(const nav_msgs::msg::Odometry::SharedPtr msg) {
    geometry_msgs::msg::TransformStamped transform;

    // 直接复用 odom 消息的时间戳和坐标系信息
    transform.header = msg->header;              // 时间戳 + 父坐标系（通常是 odom）
    transform.child_frame_id = msg->child_frame_id;  // 子坐标系（通常是 base_link）

    // 从 Odometry 的 pose 中提取平移分量
    transform.transform.translation.x = msg->pose.pose.position.x;
    transform.transform.translation.y = msg->pose.pose.position.y;
    transform.transform.translation.z = msg->pose.pose.position.z;

    // 从 Odometry 的 pose 中提取旋转分量（四元数）
    transform.transform.rotation.x = msg->pose.pose.orientation.x;
    transform.transform.rotation.y = msg->pose.pose.orientation.y;
    transform.transform.rotation.z = msg->pose.pose.orientation.z;
    transform.transform.rotation.w = msg->pose.pose.orientation.w;

    // 广播坐标变换信息
    tf_broadcaster_->sendTransform(transform);
  };
};

// ==========================================
// main 函数
// ==========================================
int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  auto node = std::make_shared<OdomTopic2TF>("odom2tf");
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
