// ============================================
// 文件名：sys_status_display.cpp
// 功能：ROS2 + Qt 融合编程 —— 系统状态可视化显示工具
// 订阅自定义的 SystemStatus 话题，用 Qt 窗口实时显示系统状态信息
// 涉及知识点：ROS2 订阅者、Qt 界面、多线程（ROS2 spin 和 Qt 事件循环并行）
// ============================================

// 【语法：#include <QApplication>】
// 引入 Qt 应用程序类，管理 GUI 应用的控制流和主设置
#include <QApplication>

// 【语法：#include <QLabel>】
// 引入 Qt 标签控件类，用于显示文本
#include <QLabel>

// 【语法：#include <QString>】
// 引入 Qt 字符串类
#include <QString>

// 【语法：#include "rclcpp/rclcpp.hpp"】
// 引入 ROS2 的 C++ 客户端库
#include "rclcpp/rclcpp.hpp"

// 【语法：#include "status_interfaces/msg/system_status.hpp"】
// 引入自定义的 SystemStatus 消息类型
// 包含：时间戳、主机名、CPU使用率、内存使用率、网络数据等信息
#include "status_interfaces/msg/system_status.hpp"

// 【语法：using 别名 —— 类型别名简化书写】
// 用 SystemStatus 代替冗长的 status_interfaces::msg::SystemStatus
using SystemStatus = status_interfaces::msg::SystemStatus;

// ==========================================
// 【语法：class SysStatusDisplay : public rclcpp::Node】
// SysStatusDisplay 类：同时继承 ROS2 节点和持有 Qt 控件
// 实现 ROS2 话题订阅 + Qt 界面更新的融合
// ==========================================
class SysStatusDisplay : public rclcpp::Node {
 public:
  SysStatusDisplay() : Node("sys_status_display") {
    // 【语法：this->create_subscription<MsgType>(topic, qos, callback)】
    // 创建订阅者，订阅 "sys_status" 话题
    //   - 10：QoS 队列深度
    //   - [&](const SystemStatus::SharedPtr msg) -> void：Lambda 回调
    //     [&] 按引用捕获，这样回调内可以使用 this 的成员
    //     收到消息后调用 get_qstr_from_msg 格式化并更新 QLabel
    subscription_ = this->create_subscription<SystemStatus>(
        "sys_status", 10, [&](const SystemStatus::SharedPtr msg) -> void {
          label_->setText(get_qstr_from_msg(msg));
        }); 
  	// 创建一个空的 SystemStatus 对象，转化成 QString 进行显示
    // 【语法：std::make_shared<SystemStatus>()】
    // 创建一个默认值的 SystemStatus 对象（初始显示全为 0）
    label_ = new QLabel(get_qstr_from_msg(std::make_shared<SystemStatus>()));
    label_->show();
  }

  // ==========================================
  // get_qstr_from_msg：将 SystemStatus 消息转换为 Qt 可显示的字符串
  // ==========================================
  // 参数：msg —— SystemStatus 消息的共享指针
  // 返回：QString —— Qt 字符串，用于 QLabel 显示
  QString get_qstr_from_msg(const SystemStatus::SharedPtr msg) {
    // 【语法：std::stringstream —— 字符串流】
    // 类似 std::cout，但输出到字符串而不是终端
    // 可以用 << 运算符拼接各种类型的数据
    std::stringstream show_str;
    show_str
        << "===========系统状态可视化显示工具============\n"
        << "数 据 时 间:\t" << msg->stamp.sec << "\ts\n"
        << "用  户  名:\t" << msg->host_name << "\t\n"
        << "CPU使用率:\t" << msg->cpu_percent << "\t%\n"
        << "内存使用率:\t" << msg->memory_percent << "\t%\n"
        << "内存总大小:\t" << msg->memory_total << "\tMB\n"
        << "剩余有效内存:\t" << msg->memory_available << "\tMB\n"
        << "网络发送量:\t" << msg->net_sent << "\tMB\n"
        << "网络接收量:\t" << msg->net_recv << "\tMB\n"
        << "==========================================";

    // 【语法：QString::fromStdString(str)】
    // 将 std::string 转换为 QString
    // show_str.str()：获取 stringstream 中的字符串内容
    return QString::fromStdString(show_str.str());
  }


 private:
  rclcpp::Subscription<SystemStatus>::SharedPtr subscription_;  // 系统状态订阅者
  QLabel* label_;  // Qt 标签控件指针，用于显示系统状态信息
};


// ==========================================
// main 函数：同时运行 ROS2 和 Qt 两个事件循环
// ==========================================
int main(int argc, char* argv[]) {
  // 初始化 ROS2
  rclcpp::init(argc, argv);

  // 创建 Qt 应用程序对象
  QApplication app(argc, argv);

  // 创建 ROS2 节点
  auto node = std::make_shared<SysStatusDisplay>();

  // 【语法：std::thread —— 创建新线程运行 ROS2 spin】
  // [&]() -> void：Lambda 按引用捕获，无返回值
  // 为什么需要新线程？
  //   - rclcpp::spin() 会阻塞当前线程（处理 ROS2 回调）
  //   - app.exec() 也会阻塞当前线程（处理 Qt 界面事件）
  //   - 两者必须同时运行，所以把 ROS2 spin 放到单独的线程中
  std::thread spin_thread([&]() -> void { rclcpp::spin(node); });

  // 【语法：spin_thread.detach() —— 分离线程】
  // 让 ROS2 spin 线程在后台独立运行
  spin_thread.detach();

  // 进入 Qt 事件循环（阻塞，直到窗口关闭）
  app.exec();

  // Qt 事件循环结束后，关闭 ROS2
  rclcpp::shutdown();
  return 0;
}
