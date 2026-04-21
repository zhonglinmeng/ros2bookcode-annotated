// ============================================
// 文件名：reliability_test.cpp
// 功能：演示 ROS2 QoS（Quality of Service）配置
// 同时创建发布者和订阅者，使用不同的 QoS 策略
// 涉及知识点：QoS 可靠性、持久性、历史记录、截止时间、SensorDataQoS
// ============================================

// 【语法：#include <nav_msgs/msg/odometry.hpp>】
// 引入里程计消息类型
#include <nav_msgs/msg/odometry.hpp>

// 【语法：#include <rclcpp/rclcpp.hpp>】
// 引入 ROS2 的 C++ 客户端库
#include <rclcpp/rclcpp.hpp>

// ==========================================
// 【语法：class OdomPublisherSubscriber : public rclcpp::Node】
// OdomPublisherSubscriber 类：同时包含发布者和订阅者，演示 QoS 配置
// ==========================================
class OdomPublisherSubscriber : public rclcpp::Node
{
public:
    OdomPublisherSubscriber() : Node("odom_publisher_subscriber")
    {
        // ==========================================
        // 【核心语法：QoS（Quality of Service）配置】
        // ==========================================
        // QoS 决定了发布者和订阅者之间的通信行为
        // 发布者和订阅者的 QoS 必须兼容才能通信

        // 【语法：rclcpp::QoS qos_profile(10)】
        // 创建 QoS 配置，参数 10 为队列深度
        rclcpp::QoS qos_profile(10);                                       // 队列深度为10

        // 【语法：reliability —— 可靠性策略】
        //   - RELIABLE：可靠传输，保证消息送达（可能重传，延迟较高）
        //   - BEST_EFFORT：尽力传输，不保证送达（不重传，延迟低）
        // 传感器数据通常用 BEST_EFFORT（丢一帧无所谓）
        // 控制指令通常用 RELIABLE（不能丢）
        qos_profile.reliability(RMW_QOS_POLICY_RELIABILITY_BEST_EFFORT);   // 可靠性策略

        // 【语法：durability —— 持久性策略】
        //   - TRANSIENT_LOCAL：持久化，新订阅者可以收到历史消息
        //   - VOLATILE：不持久化，只收到订阅后的新消息
        qos_profile.durability(RMW_QOS_POLICY_DURABILITY_TRANSIENT_LOCAL); // 持久性策略

        // 【语法：history —— 历史记录策略】
        //   - KEEP_LAST：保留最近 N 条消息（N 为队列深度）
        //   - KEEP_ALL：保留所有消息（受资源限制）
        qos_profile.history(RMW_QOS_POLICY_HISTORY_KEEP_LAST);             // 历史记录策略

        // 【语法：deadline —— 截止时间】
        // 期望消息的最大间隔时间，超过此时间未收到消息会触发事件
        // rclcpp::Duration(1, 0)：1 秒 + 0 纳秒
        qos_profile.deadline(rclcpp::Duration(1, 0));                      // 截止时间为1秒

        // 使用自定义 QoS 创建发布者
        odom_publisher_ = this->create_publisher<nav_msgs::msg::Odometry>(
            "odom", qos_profile);

        // 也可以使用预设的 QoS 配置（注释掉的代码）
        // 【语法：rclcpp::SensorDataQoS()】
        // 传感器数据预设 QoS：BEST_EFFORT + VOLATILE + KEEP_LAST
        // // 创建发布者并设置QoS为sensor
        // odom_publisher_ = this->create_publisher<nav_msgs::msg::Odometry>(
        //     "odom", rclcpp::SensorDataQoS());

        // 创建订阅者（使用 SensorDataQoS）
        // 注意：发布者用 BEST_EFFORT，订阅者也用 BEST_EFFORT（SensorDataQoS），QoS 兼容
        // 如果发布者用 RELIABLE，订阅者用 BEST_EFFORT，QoS 也兼容（订阅者降级接收）
        // 但如果发布者用 BEST_EFFORT，订阅者用 RELIABLE，QoS 不兼容，无法通信！
        odom_subscription_ = this->create_subscription<nav_msgs::msg::Odometry>(
            "odom", rclcpp::SensorDataQoS(),
            [this](const nav_msgs::msg::Odometry::SharedPtr msg)
            {
                (void)msg;  // 避免 unused warning
                RCLCPP_INFO(this->get_logger(), "收到里程计消息");
            });

        // 创建一个1秒的定时器，定时发布空的 Odometry 消息
        timer_ = this->create_wall_timer(std::chrono::seconds(1), [this]()
                                         { odom_publisher_->publish(nav_msgs::msg::Odometry()); });
    }

private:
    rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr odom_publisher_;      // 里程计发布者
    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_subscription_;  // 里程计订阅者
    rclcpp::TimerBase::SharedPtr timer_;  // 定时器
};

// ==========================================
// main 函数
// ==========================================
int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    auto odom_node = std::make_shared<OdomPublisherSubscriber>();
    rclcpp::spin(odom_node);
    rclcpp::shutdown();
    return 0;
}