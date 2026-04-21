// ============================================
// 文件名：static_tf_broadcaster.cpp
// 功能：演示 ROS2 TF 坐标变换 —— 静态坐标广播器
// 发布一次 map → target_point 的静态坐标变换（位置不变）
// 与动态广播器的区别：静态变换只需发布一次，TF 系统会缓存，不会过期
// ============================================

// 【语法：#include <memory>】
// 引入 C++ 智能指针库
#include <memory>

// 【语法：#include "geometry_msgs/msg/transform_stamped.hpp"】
// 引入坐标变换消息类型
#include "geometry_msgs/msg/transform_stamped.hpp"

// 【语法：#include "rclcpp/rclcpp.hpp"】
// 引入 ROS2 的 C++ 客户端库
#include "rclcpp/rclcpp.hpp"

// 【语法：#include "tf2/LinearMath/Quaternion.h"】
// 提供 tf2::Quaternion 类，用于表示旋转（四元数）
#include "tf2/LinearMath/Quaternion.h"

// 【语法：#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"】
// 提供 tf2 四元数和 geometry_msgs 四元数之间的转换函数
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"

// 【语法：#include "tf2_ros/static_transform_broadcaster.h"】
// 提供静态坐标广播器类
// 与 TransformBroadcaster 的区别：
//   - TransformBroadcaster：每次发布都会覆盖之前的变换，需要持续发布
//   - StaticTransformBroadcaster：只需发布一次，TF 系统会永久缓存
#include "tf2_ros/static_transform_broadcaster.h"

// ==========================================
// 【语法：class StaticTFBroadcaster : public rclcpp::Node】
// StaticTFBroadcaster 类：发布一次静态坐标变换
// ==========================================
class StaticTFBroadcaster : public rclcpp::Node {
 public:
  StaticTFBroadcaster() : Node("tf_broadcaster_node") {
    // 【语法：std::make_shared<tf2_ros::StaticTransformBroadcaster>(this)】
    // 创建静态广播器
    broadcaster_ = std::make_shared<tf2_ros::StaticTransformBroadcaster>(this);

    // 构造函数中直接发布，静态变换只需发布一次
    this->publish_tf();
  }

  // ==========================================
  // publish_tf：发布静态坐标变换
  // ==========================================
  void publish_tf() {
    geometry_msgs::msg::TransformStamped transform;
    transform.header.stamp = this->get_clock()->now();
    transform.header.frame_id = "map";           // 父坐标系：地图
    transform.child_frame_id = "target_point";   // 子坐标系：目标点

    // 设置平移分量：目标点在地图中的位置 (5.0, 3.0, 0.0)
    transform.transform.translation.x = 5.0;
    transform.transform.translation.y = 3.0;
    transform.transform.translation.z = 0.0;

    // 设置旋转分量：用欧拉角转四元数
    tf2::Quaternion quat;
    quat.setRPY(0, 0, 60 * M_PI / 180);  // 60 度转弧度，绕 Z 轴旋转 60°
    transform.transform.rotation = tf2::toMsg(quat);  // 转成消息接口类型

    // 发布静态坐标变换（只需发布一次）
    broadcaster_->sendTransform(transform);
  }

 private:
  std::shared_ptr<tf2_ros::StaticTransformBroadcaster> broadcaster_;  // 静态广播器
};

// ==========================================
// main 函数
// ==========================================
int main(int argc, char** argv) {
  rclcpp::init(argc, argv);
  auto node = std::make_shared<StaticTFBroadcaster>();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}