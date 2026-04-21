// ============================================
// 文件名：timesync_test.cpp
// 功能：演示 ROS2 消息过滤器（Message Filter）—— 时间同步器
// 订阅 IMU 和 Odometry 两个话题，按时间戳同步后一起处理
// 涉及知识点：message_filters、同步策略（ExactTime/ApproximateTime/LatestTime）
// ============================================

// 【语法：#include "message_filters/subscriber.h"】
// 引入消息过滤器的订阅者，与普通订阅者的区别：
//   - 普通订阅者：收到消息立即触发回调
//   - 过滤器订阅者：收到消息后先进入过滤器，满足条件才触发回调
#include "message_filters/subscriber.h"

// 【语法：#include "message_filters/sync_policies/approximate_time.h"】
// 大约时间同步策略：不要求时间戳完全一致，允许一定误差
#include "message_filters/sync_policies/approximate_time.h"

// 【语法：#include "message_filters/sync_policies/exact_time.h"】
// 严格时间同步策略：要求两个消息的时间戳完全一致
#include "message_filters/sync_policies/exact_time.h"

// 【语法：#include "message_filters/sync_policies/latest_time.h"】
// 最新时间同步策略：使用每个话题最新的消息进行同步
#include "message_filters/sync_policies/latest_time.h"

// 【语法：#include "message_filters/time_synchronizer.h"】
// 时间同步器：将多个过滤器订阅者按时间戳对齐
#include "message_filters/time_synchronizer.h"

// 【语法：#include "nav_msgs/msg/odometry.hpp"】
// 引入里程计消息类型
#include "nav_msgs/msg/odometry.hpp"

// 【语法：#include "rclcpp/rclcpp.hpp"】
// 引入 ROS2 的 C++ 客户端库
#include "rclcpp/rclcpp.hpp"

// 【语法：#include "sensor_msgs/msg/imu.hpp"】
// 引入 IMU 消息类型
#include "sensor_msgs/msg/imu.hpp"

// 【语法：using 别名 —— 简化类型名称】
using Imu = sensor_msgs::msg::Imu;
using Odometry = nav_msgs::msg::Odometry;
using namespace message_filters;

// ==========================================
// 同步策略选择（三选一，取消注释切换）
// ==========================================
// 严格时间对齐策略：要求时间戳完全一致（最严格，可能丢数据）
// using MySyncPolicy = sync_policies::ExactTime<Imu, Odometry>;
// 大约时间对齐策略：允许一定时间误差（推荐，平衡精度和数据量）
// using MySyncPolicy = sync_policies::ApproximateTime<Imu, Odometry>;
// 最新时间对齐策略：使用每个话题的最新消息（最宽松）
using MySyncPolicy = sync_policies::LatestTime<Imu, Odometry>;


// ==========================================
// 【语法：class TimeSyncTestNode : public rclcpp::Node】
// TimeSyncTestNode 类：订阅两个话题并按时间同步
// ==========================================
class TimeSyncTestNode : public rclcpp::Node {
public:
  TimeSyncTestNode() : Node("sync_node") {
    // 1.订阅 imu 话题并注册回调，打印时间戳
    // 【语法：std::make_shared<Subscriber<MsgType>>(node, topic)】
    // 创建过滤器订阅者
    imu_sub_ = std::make_shared<Subscriber<Imu>>(this, "imu");
    imu_sub_->registerCallback<Imu::SharedPtr>(
        [&](const Imu::SharedPtr &imu_msg) {
          RCLCPP_INFO(get_logger(), "imu(%u,%u)", imu_msg->header.stamp.sec,
                      imu_msg->header.stamp.nanosec);
        });

    // 2.订阅 odom 话题并注册回调，打印时间戳
    odom_sub_ = std::make_shared<Subscriber<Odometry>>(this, "odom");
    odom_sub_->registerCallback<Odometry::SharedPtr>(
        [&](const Odometry::SharedPtr &odom_msg) {
          RCLCPP_INFO(get_logger(), "odom(%u,%u)", odom_msg->header.stamp.sec,
                      odom_msg->header.stamp.nanosec);
        });

    // 3.创建对应策略的同步器，同步两个话题
    // 【语法：Synchronizer<MySyncPolicy>(policy, sub1, sub2)】
    // 创建同步器，将两个订阅者按选定策略同步
    synchronizer_ = std::make_shared<Synchronizer<MySyncPolicy>>(
        MySyncPolicy(), *imu_sub_, *odom_sub_);

    // 注册同步回调：当两个话题的消息时间对齐后，一起触发此回调
    synchronizer_->registerCallback(
        std::bind(&TimeSyncTestNode::result_callback, this,
                  std::placeholders::_1, std::placeholders::_2));
  }

private:
  // ==========================================
  // result_callback：同步回调，两个消息时间对齐后触发
  // ==========================================
  // 参数：
  //   - imu_msg：IMU 消息的常量共享指针
  //   - odom_msg：Odometry 消息的常量共享指针
  // 【语法：ConstSharedPtr —— 常量共享指针】
  // 与 SharedPtr 的区别：ConstSharedPtr 指向的对象不能被修改
  void result_callback(const Imu::ConstSharedPtr imu_msg,
                       const Odometry::ConstSharedPtr odom_msg) {
    RCLCPP_INFO(get_logger(), "imu(%u,%u),odom(%u,%u))",
                imu_msg->header.stamp.sec, imu_msg->header.stamp.nanosec,
                odom_msg->header.stamp.sec, odom_msg->header.stamp.nanosec);
  }

  std::shared_ptr<Subscriber<Imu>> imu_sub_;          // IMU 过滤器订阅者
  std::shared_ptr<Subscriber<Odometry>> odom_sub_;     // Odometry 过滤器订阅者
  std::shared_ptr<Synchronizer<MySyncPolicy>> synchronizer_;  // 时间同步器
};

// ==========================================
// main 函数
// ==========================================
int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  auto node = std::make_shared<TimeSyncTestNode>();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}