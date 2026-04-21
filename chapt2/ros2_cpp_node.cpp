// ============================================
// 文件名：ros2_cpp_node.cpp
// 功能：ROS2 最小 C++ 节点（独立版本，不依赖工作空间）
// 创建一个最简单的 ROS2 节点，打印一条日志信息
// ============================================

// 【语法：#include "rclcpp/rclcpp.hpp"】
// 引入 ROS2 的 C++ 客户端库，提供 Node 等核心类
#include "rclcpp/rclcpp.hpp"

// 【语法：int main(int argc, char **argv) —— 程序入口函数】
//   argc：命令行参数个数
//   argv：命令行参数内容
int main(int argc, char **argv)
{
    // 【语法：rclcpp::init(argc, argv) —— 初始化 ROS2】
    // 必须在使用任何 ROS2 功能之前调用
    rclcpp::init(argc, argv);

    // 【语法：auto + std::make_shared —— 创建智能指针对象】
    //   auto：编译器自动推导类型（这里是 std::shared_ptr<rclcpp::Node>）
    //   std::make_shared<rclcpp::Node>("cpp_node")：在堆上创建一个 Node 对象
    //     - "cpp_node" 是节点的名称
    //     - 返回一个 shared_ptr（共享智能指针），自动管理内存
    auto node = std::make_shared<rclcpp::Node>("cpp_node");

    // 【语法：RCLCPP_INFO —— 宏，打印日志】
    //   node->get_logger()：获取节点的日志器
    //   "你好 C++ 节点！"：要打印的字符串
    RCLCPP_INFO(node->get_logger(), "你好 C++ 节点！");

    // 【语法：rclcpp::spin(node) —— 进入事件循环】
    // 让节点持续运行，处理回调函数
    rclcpp::spin(node);

    // 【语法：rclcpp::shutdown() —— 关闭 ROS2】
    rclcpp::shutdown();
    return 0;
}