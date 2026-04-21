// ============================================
// 文件名：dynamic_tf_broadcaster.cpp
// 功能：演示 ROS2 TF 坐标变换 —— 动态坐标广播器
// 定时发布 map → base_link 的坐标变换（位置随时间变化）
// 涉及知识点：tf2_ros::TransformBroadcaster、四元数、定时器
// ============================================

// 【语法：#include <memory>】
// 引入 C++ 智能指针库
#include <memory>

// 【语法：#include "geometry_msgs/msg/transform_stamped.hpp"】
// 引入坐标变换消息类型，包含父坐标系、子坐标系、平移和旋转
#include "geometry_msgs/msg/transform_stamped.hpp"

// 【语法：#include "rclcpp/rclcpp.hpp"】
// 引入 ROS2 的 C++ 客户端库
#include "rclcpp/rclcpp.hpp"

// 【语法：#include "tf2/LinearMath/Quaternion.h"】
// 提供 tf2::Quaternion 类，用于表示旋转（四元数）
// 四元数是表示 3D 旋转的数学工具，避免了欧拉角的万向锁问题
#include "tf2/LinearMath/Quaternion.h"

// 【语法：#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"】
// 提供 tf2 四元数和 geometry_msgs 四元数之间的转换函数
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"

// 【语法：#include "tf2_ros/transform_broadcaster.h"】
// 提供 tf2_ros::TransformBroadcaster 类，用于广播坐标变换
#include "tf2_ros/transform_broadcaster.h"

// 【语法：#include <chrono>】
// 引入时间相关头文件
#include <chrono>

// 【语法：using namespace std::chrono_literals】
// 使用时间字面量，如 10ms
using namespace std::chrono_literals;

// ==========================================
// 【语法：class DynamicTFBroadcaster : public rclcpp::Node】
// DynamicTFBroadcaster 类：定时发布动态坐标变换
// ==========================================
class DynamicTFBroadcaster : public rclcpp::Node
{
public:
  DynamicTFBroadcaster() : Node("dynamic_tf_broadcaster")
  {
    // 【语法：std::make_shared<tf2_ros::TransformBroadcaster>(this)】
    // 创建 TF 广播器，传入 this（节点指针），用于发布坐标变换
    tf_broadcaster_ = std::make_shared<tf2_ros::TransformBroadcaster>(this);

    // 创建定时器，每 10ms 发布一次坐标变换（100Hz）
    timer_ = create_wall_timer(10ms, std::bind(&DynamicTFBroadcaster::publishTransform, this));
  }

  // ==========================================
  // publishTransform：发布坐标变换
  // ==========================================
  void publishTransform()
  {
    // 【语法：geometry_msgs::msg::TransformStamped】
    // 坐标变换消息，包含：
    //   - header：时间戳和父坐标系
    //   - child_frame_id：子坐标系
    //   - transform：平移（translation）和旋转（rotation）
    geometry_msgs::msg::TransformStamped transform;

    // 设置时间戳为当前时间
    transform.header.stamp = this->get_clock()->now();

    // 设置父坐标系为 "map"（地图坐标系）
    transform.header.frame_id = "map";

    // 设置子坐标系为 "base_link"（机器人本体坐标系）
    transform.child_frame_id = "base_link";

    // 设置平移分量（x, y, z）
    // 这里是固定的 (2.0, 3.0, 0.0)，表示机器人在地图中的位置
    transform.transform.translation.x = 2.0;
    transform.transform.translation.y = 3.0;
    transform.transform.translation.z = 0.0;

    // 【语法：tf2::Quaternion —— 四元数】
    // 创建四元数对象，用于表示旋转
    tf2::Quaternion quat;

    // 【语法：quat.setRPY(roll, pitch, yaw)】
    // 用欧拉角（弧度制）设置四元数
    //   - RPY = Roll(翻滚) Pitch(俯仰) Yaw(偏航)
    //   - 30 * M_PI / 180：将 30 度转换为弧度
    //   - 这里只设置了 yaw = 30°，表示机器人绕 Z 轴旋转了 30 度
    quat.setRPY(0, 0, 30 * M_PI / 180);

    // 【语法：tf2::toMsg(quat)】
    // 将 tf2::Quaternion 转换为 geometry_msgs::msg::Quaternion 消息类型
    transform.transform.rotation = tf2::toMsg(quat);

    // 【语法：tf_broadcaster_->sendTransform(transform)】
    // 广播坐标变换，所有监听此变换的节点都能收到
    tf_broadcaster_->sendTransform(transform);
  }

private:
  std::shared_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;  // TF 广播器
  rclcpp::TimerBase::SharedPtr timer_;  // 定时器
};

// ==========================================
// main 函数
// ==========================================
int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<DynamicTFBroadcaster>();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}