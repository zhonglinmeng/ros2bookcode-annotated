// ============================================
// 文件名：test_plugin.cpp
// 功能：演示 pluginlib 插件加载器的使用
// 通过命令行参数动态加载不同的运动控制器插件
// 涉及知识点：pluginlib::ClassLoader、动态插件加载
// ============================================

// 【语法：#include "motion_control_system/motion_control_interface.hpp"】
// 引入运动控制器的基类（接口），所有插件都继承自这个基类
#include "motion_control_system/motion_control_interface.hpp"

// 【语法：#include <pluginlib/class_loader.hpp>】
// 引入 pluginlib 的类加载器，用于在运行时动态加载插件
#include <pluginlib/class_loader.hpp>

// ==========================================
// main 函数：通过命令行参数动态加载插件
// ==========================================
int main(int argc, char **argv) {
  // 判断参数数量是否合法
  // argv[0] 是可执行文件名，argv[1] 是插件名称
  if (argc != 2)
    return 0;

  // 通过命令行参数，选择要加载的插件
  std::string controller_name = argv[1];

  // ==========================================
  // 1.创建插件加载器
  // ==========================================
  // 【语法：pluginlib::ClassLoader<BaseClass>(package_name, base_class_name)】
  //   - "motion_control_system"：插件所在的 ROS2 功能包名称
  //   - "motion_control_system::MotionController"：基类的完整类型名
  // ClassLoader 会读取功能包中的插件描述文件，找到所有注册的插件
  pluginlib::ClassLoader<motion_control_system::MotionController>
      controller_loader("motion_control_system",
                        "motion_control_system::MotionController");

  // ==========================================
  // 2.使用加载器加载指定名称的插件
  // ==========================================
  // 【语法：class_loader.createSharedInstance(plugin_name)】
  // 根据插件名称动态创建插件实例，返回基类指针的 shared_ptr
  // 插件名称在 plugins.xml 中定义
  auto controller = controller_loader.createSharedInstance(controller_name);

  // ==========================================
  // 3.调用插件的方法
  // ==========================================
  // 通过基类指针调用虚函数，实际执行的是插件类中的实现
  // 这就是多态的威力：调用者不需要知道具体是哪个插件
  controller->start();
  controller->stop();
  return 0;
}