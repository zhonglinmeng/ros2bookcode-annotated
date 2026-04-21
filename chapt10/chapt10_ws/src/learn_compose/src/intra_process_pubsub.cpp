// ============================================
// 文件名：intra_process_pubsub.cpp
// 功能：演示 ROS2 进程内通信（Intra-Process Communication）
// 在同一个进程内创建 Talker 和 Listener 节点，使用进程内通信避免数据拷贝
// 涉及知识点：NodeOptions、use_intra_process_comms、SingleThreadedExecutor
// ============================================

// 【语法：#include "learn_compose/listener.hpp"】
// 引入 Listener 节点的头文件
#include "learn_compose/listener.hpp"

// 【语法：#include "learn_compose/talker.hpp"】
// 引入 Talker 节点的头文件
#include "learn_compose/talker.hpp"

// 【语法：#include "rclcpp/rclcpp.hpp"】
// 引入 ROS2 的 C++ 客户端库
#include "rclcpp/rclcpp.hpp"

// ==========================================
// main 函数：在同一个进程中运行两个节点
// ==========================================
int main(int argc, char *argv[]) {
  rclcpp::init(argc, argv);

  // 【语法：rclcpp::executors::SingleThreadedExecutor】
  // 单线程执行器：所有回调在同一个线程中顺序执行
  // 另一种选择是 MultiThreadedExecutor（多线程执行器）
  rclcpp::executors::SingleThreadedExecutor executor;

  // 【语法：rclcpp::NodeOptions —— 节点配置选项】
  // 用于设置节点的各种行为参数
  rclcpp::NodeOptions options;

  // 【语法：options.use_intra_process_comms(true)】
  // 启用进程内通信：
  //   - 当发布者和订阅者在同一个进程时，直接传递指针而不序列化/反序列化
  //   - 避免了数据拷贝，大幅提升通信效率
  //   - 这是 ROS2 相比 ROS1 的重要性能优化
  options.use_intra_process_comms(true);

  // 创建 Talker 和 Listener 节点，传入配置选项
  auto talker = std::make_shared<learn_compose::Talker>(options);
  auto listener = std::make_shared<learn_compose::Listener>(options);

  // 【语法：executor.add_node(node)】
  // 将节点添加到执行器中，执行器负责调度节点的回调
  executor.add_node(talker);
  executor.add_node(listener);

  // 【语法：executor.spin()】
  // 开始执行所有已添加节点的回调，阻塞直到收到 Ctrl+C
  executor.spin();

  rclcpp::shutdown();

  return 0;
}