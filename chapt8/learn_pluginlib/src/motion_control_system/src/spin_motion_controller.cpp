// ============================================
// 文件名：spin_motion_controller.cpp
// 功能：演示 pluginlib 插件机制 —— 旋转运动控制器插件实现
// 实现 MotionController 基类的 start() 和 stop() 接口
// 这是一个最简单的插件示例，仅打印日志
// ============================================

// 【语法：#include <iostream>】
// 引入 C++ 标准输入输出库
#include <iostream>

// 【语法：#include "motion_control_system/spin_motion_controller.hpp"】
// 引入旋转运动控制器的头文件（包含类声明）
#include "motion_control_system/spin_motion_controller.hpp"

// 【语法：namespace —— 命名空间】
namespace motion_control_system
{
    // ==========================================
    // start：启动旋转运动控制
    // ==========================================
    void SpinMotionController::start()
    {
        // 实现旋转运动控制逻辑（这里只是打印日志）
        std::cout << "SpinMotionController::start" << std::endl;
    }

    // ==========================================
    // stop：停止旋转运动控制
    // ==========================================
    void SpinMotionController::stop()
    {
        // 停止运动控制（这里只是打印日志）
        std::cout << "SpinMotionController::stop" << std::endl;
    }
} // namespace motion_control_system

// ==========================================
// 【语法：PLUGINLIB_EXPORT_CLASS —— 插件注册宏】
// 将 SpinMotionController 类注册为 MotionController 基类类型的插件
// 这样 pluginlib 就可以通过类名动态加载这个插件
// ==========================================
#include "pluginlib/class_list_macros.hpp"
PLUGINLIB_EXPORT_CLASS(motion_control_system::SpinMotionController, motion_control_system::MotionController)