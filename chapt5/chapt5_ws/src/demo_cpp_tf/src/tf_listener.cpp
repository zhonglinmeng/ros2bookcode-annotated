// ============================================
// 文件名：tf_listener.cpp
// 功能：演示 ROS2 TF 坐标变换 —— 坐标监听器
// 定时查询 base_link → target_point 的坐标变换，并打印平移和旋转分量
// 涉及知识点：tf2_ros::Buffer、tf2_ros::TransformListener、四元数转欧拉角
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
// 提供 tf2::Quaternion 类
#include "tf2/LinearMath/Quaternion.h"

// 【语法：#include "tf2/utils.h"】
// 提供 tf2 工具函数，如 tf2::getEulerYPR（四元数转欧拉角）
#include "tf2/utils.h"

// 【语法：#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"】
// 提供消息类型转换函数
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"

// 【语法：#include "tf2_ros/buffer.h"】
// 提供 TF 缓冲类 Buffer
// Buffer 会缓存所有接收到的坐标变换，供查询使用
#include "tf2_ros/buffer.h"

// 【语法：#include "tf2_ros/transform_listener.h"】
// 提供坐标监听器类 TransformListener
// 监听器自动订阅 /tf 和 /tf_static 话题，将变换存入 Buffer
#include "tf2_ros/transform_listener.h"

// 【语法：#include <chrono>】
// 引入时间相关头文件
#include <chrono>

using namespace std::chrono_literals;

// ==========================================
// 【语法：class TFListener : public rclcpp::Node】
// TFListener 类：定时查询并打印坐标变换
// ==========================================
class TFListener : public rclcpp::Node {
 public:
  TFListener() : Node("tf_listener") {
    // 【语法：std::make_unique<tf2_ros::Buffer>(clock)】
    // 创建 TF 缓冲区，传入节点的时钟
    //   - make_unique：创建 unique_ptr（独占智能指针），和 make_shared 类似
    //     但 unique_ptr 不能被复制，只能被移动，适合"只有一个拥有者"的场景
    buffer_ = std::make_unique<tf2_ros::Buffer>(this->get_clock());

    // 【语法：std::make_shared<tf2_ros::TransformListener>(*buffer_, this)】
    // 创建 TF 监听器，将接收到的变换存入 buffer_
    //   - *buffer_：解引用 unique_ptr 获取 Buffer 的引用
    //   - this：节点指针
    listener_ = std::make_shared<tf2_ros::TransformListener>(*buffer_, this);

    // 创建定时器，每 5 秒查询一次坐标变换
    timer_ = this->create_wall_timer(5s, std::bind(&TFListener::getTransform, this));
  }

  // ==========================================
  // getTransform：查询并打印坐标变换
  // ==========================================
  void getTransform() {
    try {
      // 【语法：buffer_->lookupTransform(target_frame, source_frame, time, timeout)】
      // 查询从 source_frame 到 target_frame 的坐标变换
      //   - "base_link"：目标坐标系（要变换到的坐标系）
      //   - "target_point"：源坐标系（要变换的坐标系）
      //   - this->get_clock()->now()：查询最新时刻的变换
      //   - rclcpp::Duration::from_seconds(1.0f)：超时时间 1 秒
      const auto transform = buffer_->lookupTransform(
          "base_link", "target_point", this->get_clock()->now(),
          rclcpp::Duration::from_seconds(1.0f));

      // 获取变换的平移和旋转分量
      const auto &translation = transform.transform.translation;
      const auto &rotation = transform.transform.rotation;

      // 【语法：tf2::getEulerYPR(quaternion, yaw, pitch, roll)】
      // 将四元数转换为欧拉角（YPR = Yaw Pitch Roll）
      //   - yaw：偏航角（绕 Z 轴旋转）
      //   - pitch：俯仰角（绕 Y 轴旋转）
      //   - roll：翻滚角（绕 X 轴旋转）
      double yaw, pitch, roll;
      tf2::getEulerYPR(rotation, yaw, pitch, roll);

      RCLCPP_INFO(get_logger(), "平移分量: (%f, %f, %f)", translation.x,
                  translation.y, translation.z);
      RCLCPP_INFO(get_logger(), "旋转分量: (%f, %f, %f)", roll, pitch, yaw);
    } catch (tf2::TransformException &ex) {
      // 【语法：try-catch 异常处理】
      // 如果变换不存在（如广播器还没启动），会抛出 TransformException
      // ex.what()：获取异常的描述信息
      RCLCPP_WARN(get_logger(), "异常: %s", ex.what());
    }
  }

 private:
  std::unique_ptr<tf2_ros::Buffer> buffer_;          // TF 缓冲区（独占指针）
  std::shared_ptr<tf2_ros::TransformListener> listener_;  // TF 监听器
  rclcpp::TimerBase::SharedPtr timer_;                // 定时器
};

// ==========================================
// main 函数
// ==========================================
int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  auto node = std::make_shared<TFListener>();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}