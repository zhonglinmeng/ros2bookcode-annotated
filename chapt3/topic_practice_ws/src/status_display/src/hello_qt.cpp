// ============================================
// 文件名：hello_qt.cpp
// 功能：Qt 最简单的 Hello World 程序
// 演示如何使用 Qt 库创建一个带标签的窗口
// Qt 是一个跨平台的 C++ GUI 框架，ROS2 中常用于可视化界面
// ============================================

// 【语法：#include <QApplication>】
// 引入 Qt 应用程序类，管理 GUI 应用的控制流和主设置
// 每个 Qt GUI 程序必须有且只有一个 QApplication 对象
#include <QApplication>

// 【语法：#include <QLabel>】
// 引入 Qt 标签控件类，用于显示文本或图片
#include <QLabel>

// 【语法：#include <QString>】
// 引入 Qt 字符串类，Qt 中使用 QString 而非 std::string 来处理字符串
#include <QString>

// 【语法：int main(int argc, char* argv[]) —— 程序入口函数】
int main(int argc, char* argv[]) {
  // 【语法：QApplication app(argc, argv)】
  // 创建 Qt 应用程序对象，初始化 Qt 资源
  // 必须在任何 Qt GUI 组件之前创建
  QApplication app(argc, argv);

  // 【语法：new QLabel()】
  // 在堆上创建一个 QLabel 对象（Qt 的标签控件）
  // Qt 中控件通常用 new 创建，由 Qt 的父子对象机制管理内存
  QLabel* label = new QLabel();

  // 【语法：QString::fromStdString("...")】
  // 将 C++ 标准库的 std::string 转换为 Qt 的 QString
  QString message = QString::fromStdString("Hello Qt!");

  // 【语法：label->setText(message)】
  // 设置标签显示的文本内容
  label->setText(message);

  // 【语法：label->show()】
  // 显示标签控件（默认创建的控件是隐藏的，必须调用 show() 才能显示）
  label->show();

  // 【语法：app.exec()】
  // 进入 Qt 的事件循环，程序在这里阻塞
  // 持续处理用户输入、窗口事件等，直到窗口关闭
  // 类似 ROS2 的 rclcpp::spin()
  app.exec();
  return 0;
}