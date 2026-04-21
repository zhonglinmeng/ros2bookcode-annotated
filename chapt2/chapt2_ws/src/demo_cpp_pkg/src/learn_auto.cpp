// ============================================
// 文件名：learn_auto.cpp
// 功能：演示 C++11 中 auto 关键字的用法
// auto 可以让编译器自动推导变量的类型，简化代码书写
// 在 ROS2 中大量使用 auto，比如 auto node = std::make_shared<...>()
// ============================================

// 【语法：#include <iostream>】
// 引入 C++ 标准输入输出库，提供 std::cout 和 std::endl
#include <iostream>

// 【语法：int main() —— 程序入口函数】
int main()
{
    // 【语法：auto —— 自动类型推导】
    // auto 让编译器根据右侧的初始值自动推导变量的类型
    //   - auto x = 5;       → 编译器推导 x 为 int 类型（5 是整数）
    //   - auto y = 3.14;    → 编译器推导 y 为 double 类型（3.14 是浮点数）
    //   - auto z = 'a';     → 编译器推导 z 为 char 类型（'a' 是字符）
    //
    // 好处：不用手写冗长的类型名，特别是在类型很复杂时（如智能指针、迭代器）
    auto x = 5;
    auto y = 3.14;
    auto z = 'a';

    // 打印各变量的值，验证 auto 推导的类型是否正确
    std::cout << x << std::endl;
    std::cout << y << std::endl;
    std::cout << z << std::endl;

    return 0;
}