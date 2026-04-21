#include "rclcpp/rclcpp.hpp"

// ============================================
// 文件名：cpp_node.cpp
// 功能：ROS2 最小 C++ 节点
// ============================================

// 【语法：#include —— 预处理器指令，引入头文件】
// 把 rclcpp 库的头文件包含进来，这样才能使用 ROS2 的 C++ 接口
#include "rclcpp/rclcpp.hpp"

// 【语法：int main(int argc, char **argv) —— 程序入口函数】
// 所有 C++ 程序都从 main 函数开始执行
//   argc：命令行参数的个数
//   argv：命令行参数的内容
int main(int argc, char **argv)
{
    // 【语法：rclcpp::init(argc, argv) —— 初始化 ROS2】
    // 必须在使用任何 ROS2 功能之前调用
    //   rclcpp：命名空间（namespace），用 :: 表示层级
    //   init：rclcpp 命名空间下的一个函数
    rclcpp::init(argc, argv);

    // 【语法：auto + std::make_shared —— 创建智能指针对象】
    //   auto：让编译器自动推导类型（这里是 std::shared_ptr<rclcpp::Node>）
    //   std::make_shared<rclcpp::Node>("cpp_node")：在堆上创建一个 Node 对象
    //     - "cpp_node" 是节点的名称
    //     - 返回一个 shared_ptr（共享智能指针），自动管理内存
    auto node = std::make_shared<rclcpp::Node>("cpp_node");

    // 【语法：RCLCPP_INFO —— 宏，打印日志】
    //   node->get_logger()：获取节点的日志器
    //     - node 是 shared_ptr（指针），所以用 -> 访问成员
    //     - get_logger() 是 Node 类的成员函数，返回 logger 对象
    //   "你好 C++ 节点！"：要打印的字符串
    RCLCPP_INFO(node->get_logger(), "你好 C++ 节点！");

    // 【语法：rclcpp::spin(node) —— 进入事件循环】
    // 让节点持续运行，处理回调函数（如订阅消息的回调）
    // 程序会阻塞在这里，直到收到 Ctrl+C 信号
    rclcpp::spin(node);

    // 【语法：rclcpp::shutdown() —— 关闭 ROS2】
    // 清理资源，与 init 配对使用
    rclcpp::shutdown();
    
    // 【语法：return 0 —— 程序正常退出】
    return 0;
}