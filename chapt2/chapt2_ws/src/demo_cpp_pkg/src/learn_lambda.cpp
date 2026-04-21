// ============================================
// 文件名：learn_lambda.cpp
// 功能：演示 C++11 中 Lambda 表达式的基本用法
// Lambda 是匿名函数，可以直接写在代码中，在 ROS2 中广泛用于回调函数
// ============================================

// 【语法：#include <iostream>】
// 引入 C++ 标准输入输出库
#include <iostream>

// 【语法：#include <algorithm>】
// 引入算法库，提供各种通用算法（如 sort、find 等）
#include <algorithm>

// 【语法：int main() —— 程序入口函数】
int main()
{
    // ==========================================
    // 第 1 个 Lambda：带参数和返回值的 Lambda
    // ==========================================
    // 【语法：Lambda 表达式】
    // 完整语法：[捕获列表](参数列表) -> 返回类型 { 函数体 }
    //
    // 逐个拆解：
    //   []           —— 捕获列表：空的，不捕获任何外部变量
    //   (int a, int b) —— 参数列表：两个 int 参数
    //   -> int       —— 返回类型：返回 int
    //   { return a + b; } —— 函数体：返回两数之和
    //
    // auto：编译器自动推导类型，Lambda 的类型是编译器生成的匿名类
    auto add = [](int a, int b) -> int { return a + b; };

    // 调用 Lambda，和调用普通函数一样
    int sum = add(3, 5);

    // ==========================================
    // 第 2 个 Lambda：捕获外部变量的 Lambda
    // ==========================================
    // 【语法：Lambda 捕获列表 [sum]】
    //   [sum] —— 按值捕获外部变量 sum（复制一份到 Lambda 内部）
    //   ()    —— 无参数
    //   -> void —— 无返回值
    //
    // 和第一个 Lambda 的区别：
    //   - 第一个 [] 空捕获，Lambda 内部不能使用外部变量
    //   - 这个 [sum] 捕获了 sum，Lambda 内部可以使用 sum 的值
    auto print_sum = [sum]()->void { std::cout << "3 + 5 = " << sum << std::endl; };

    // 调用第二个 Lambda
    print_sum();
    return 0;
}