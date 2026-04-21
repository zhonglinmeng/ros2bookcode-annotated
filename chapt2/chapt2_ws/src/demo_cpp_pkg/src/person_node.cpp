// ============================================
// 文件名：person_node.cpp
// 功能：演示 ROS2 中自定义节点类的写法
// 通过继承 rclcpp::Node 创建一个 PersonNode 类，封装人的属性和行为
// 这是 ROS2 中最常用的编程模式：将节点逻辑封装在类中
// ============================================

// 【语法：#include <string>】
// 引入 C++ 字符串库，提供 std::string
#include <string>

// 【语法：#include "rclcpp/rclcpp.hpp"】
// 引入 ROS2 的 C++ 客户端库，提供 Node、Publisher、Subscriber 等核心类
#include "rclcpp/rclcpp.hpp"

// ==========================================
// 【语法：class PersonNode : public rclcpp::Node —— 继承】
// PersonNode 继承自 rclcpp::Node，拥有 Node 的所有功能
//   - public 继承：父类的 public 成员在子类中仍然是 public
//   - 继承后可以添加自己的成员变量和成员函数
// 这是 ROS2 中创建自定义节点的标准方式
// ==========================================
class PersonNode : public rclcpp::Node
{
private:
  // 【语法：成员变量命名约定 —— 末尾加下划线 _】
  // ROS2 代码规范：私有成员变量以 _ 结尾，方便区分局部变量和成员变量
  std::string name_;  // 人名
  int age_;           // 年龄

public:
  // ==========================================
  // 【语法：构造函数 + 初始化列表】
  // PersonNode(const std::string &node_name, const std::string &name, const int &age)
  //   - node_name：ROS2 节点名称
  //   - name：人名
  //   - age：年龄
  //
  // 【语法：: Node(node_name) —— 初始化列表】
  // 在构造函数体执行之前，先调用父类 Node 的构造函数
  // 必须调用，因为 Node 没有默认构造函数
  // ==========================================
  PersonNode(const std::string &node_name,
             const std::string &name,
             const int &age) : Node(node_name)
  {
    // 【语法：this-> 指针】
    // this 指向当前对象，this->name_ 表示当前对象的 name_ 成员
    // 用于区分同名的参数和成员变量（参数 name vs 成员 name_）
    this->name_ = name;
    this->age_ = age;
  };

  // ==========================================
  // eat 函数：人的行为 —— 吃东西
  // ==========================================
  // 参数：food_name —— 食物名称（const 引用传递，高效且安全）
  void eat(const std::string &food_name)
  {
    // 【语法：RCLCPP_INFO —— ROS2 日志宏】
    //   - this->get_logger()：获取当前节点的日志器
    //   - 格式化字符串：类似 printf 的格式
    //     %s —— 字符串，%d —— 整数
    //   - name_.c_str()：将 std::string 转为 C 风格字符串（const char*）
    //     因为 %s 需要 const char* 类型
    RCLCPP_INFO(this->get_logger(), "我是%s，今年%d岁，我现在正在吃%s",
                name_.c_str(), age_, food_name.c_str());
  };
};

// ==========================================
// main 函数：创建 PersonNode 节点并运行
// ==========================================
int main(int argc, char **argv)
{
  // 【语法：rclcpp::init(argc, argv) —— 初始化 ROS2】
  // 必须在使用任何 ROS2 功能之前调用
  rclcpp::init(argc, argv);

  // 【语法：std::make_shared<PersonNode>(...) —— 创建节点的智能指针】
  //   - 在堆上创建 PersonNode 对象
  //   - 返回 shared_ptr，ROS2 的 spin 函数需要 shared_ptr 类型的节点
  //   - "cpp_node"：节点名称，"法外狂徒张三"：人名，18：年龄
  auto node = std::make_shared<PersonNode>("cpp_node", "法外狂徒张三", 18);

  // 调用 PersonNode 的成员函数
  node->eat("鱼香ROS");

  // 【语法：rclcpp::spin(node) —— 进入事件循环】
  // 让节点持续运行，处理回调函数
  rclcpp::spin(node);

  // 【语法：rclcpp::shutdown() —— 关闭 ROS2】
  rclcpp::shutdown();
  return 0;
}