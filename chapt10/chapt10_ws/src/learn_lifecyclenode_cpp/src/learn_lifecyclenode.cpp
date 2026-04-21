// ============================================
// 文件名：learn_lifecyclenode.cpp
// 功能：演示 ROS2 生命周期节点（Lifecycle Node）
// 生命周期节点有明确的状态机：Unconfigured → Inactive → Active → Finalized
// 可以在外部控制节点的启动、停止、配置等，提高系统的可靠性
// 涉及知识点：LifecycleNode、状态转换回调、on_configure/on_activate/on_deactivate/on_shutdown
// ============================================

// 【语法：#include "rclcpp/rclcpp.hpp"】
// 引入 ROS2 的 C++ 客户端库
#include "rclcpp/rclcpp.hpp"

// 【语法：#include "rclcpp_lifecycle/lifecycle_node.hpp"】
// 引入生命周期节点库，提供 LifecycleNode 基类
// 与普通 Node 的区别：
//   - Node：创建后直接运行，无法控制启停
//   - LifecycleNode：有状态机，可以通过外部命令控制状态转换
#include "rclcpp_lifecycle/lifecycle_node.hpp"

// 【语法：using 别名 —— 简化回调返回类型】
// CallbackReturn 是状态转换回调的返回类型
//   - SUCCESS：转换成功
//   - FAILURE：转换失败
//   - ERROR：转换出错
using CallbackReturn =
    rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn;

// ==========================================
// 【语法：class LearnLifeCycleNode : public rclcpp_lifecycle::LifecycleNode】
// LearnLifeCycleNode 类：继承自 LifecycleNode
// 演示生命周期节点的四个关键状态转换回调
// ==========================================
class LearnLifeCycleNode : public rclcpp_lifecycle::LifecycleNode {
public:
  LearnLifeCycleNode()
      : rclcpp_lifecycle::LifecycleNode("lifecyclenode") {
    timer_period_ = 1.0;
    timer_ = nullptr;  // 初始时定时器为空
    RCLCPP_INFO(get_logger(), "%s: 已创建", get_name());
  }

  // ==========================================
  // on_configure：配置回调
  // ==========================================
  // 状态转换：Unconfigured → Inactive
  // 在此阶段进行参数读取、资源分配等初始化工作
  // 【语法：override —— 重写基类的虚函数】
  // 【语法：const rclcpp_lifecycle::State &state —— 当前状态引用】
  CallbackReturn on_configure(const rclcpp_lifecycle::State &state) override {
    (void)state;  // 避免 unused parameter 警告
    timer_period_ = 1.0;
    RCLCPP_INFO(get_logger(), "on_configure():配置周期 timer_period");
    return rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::
        CallbackReturn::SUCCESS;
  }

  // ==========================================
  // on_activate：激活回调
  // ==========================================
  // 状态转换：Inactive → Active
  // 在此阶段启动定时器、发布者等，节点开始正常工作
  CallbackReturn on_activate(const rclcpp_lifecycle::State &state) override {
    (void)state;
    // 创建定时器，激活后开始周期性打印
    timer_ = create_wall_timer(
        std::chrono::seconds(static_cast<int>(timer_period_)),
        [this]() { RCLCPP_INFO(get_logger(), "定时器打印进行中..."); });
    RCLCPP_INFO(get_logger(), "on_activate():处理激活指令，创建定时器");
    return rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::
        CallbackReturn::SUCCESS;
  }

  // ==========================================
  // on_deactivate：失活回调
  // ==========================================
  // 状态转换：Active → Inactive
  // 在此阶段停止定时器、发布者等，暂停节点工作
  CallbackReturn on_deactivate(const rclcpp_lifecycle::State &state) override {
    (void)state;
    // 【语法：timer_.reset()】
    // 释放智能指针，销毁定时器，停止周期性回调
    timer_.reset();
    RCLCPP_INFO(get_logger(), "on_deactivate():处理失活指令，停止定时器");
    return rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::
        CallbackReturn::SUCCESS;
  }

  // ==========================================
  // on_shutdown：关闭回调
  // ==========================================
  // 状态转换：任意状态 → Finalized
  // 在此阶段清理所有资源
  CallbackReturn on_shutdown(const rclcpp_lifecycle::State &state) override {
    (void)state;
    timer_.reset();
    RCLCPP_INFO(get_logger(), "on_shutdown():处理关闭指令");
    return rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::
        CallbackReturn::SUCCESS;
  }

private:
  rclcpp::TimerBase::SharedPtr timer_;  // 定时器
  double timer_period_;  // 定时器周期
};

// ==========================================
// main 函数
// ==========================================
int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  auto node = std::make_shared<LearnLifeCycleNode>();

  // 【语法：rclcpp::spin(node->get_node_base_interface())】
  // 生命周期节点需要传入 get_node_base_interface() 而非节点本身
  // 因为 spin 需要的是节点的基础接口，而非生命周期接口
  rclcpp::spin(node->get_node_base_interface());
  rclcpp::shutdown();
  return 0;
}
