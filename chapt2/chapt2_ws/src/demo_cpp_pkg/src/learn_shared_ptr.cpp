// ============================================
// 文件名：learn_shared_ptr.cpp
// 功能：演示 C++11 中 std::shared_ptr（共享智能指针）的用法
// shared_ptr 可以自动管理动态内存，当引用计数降为 0 时自动释放内存
// 在 ROS2 中几乎所有节点、发布者、订阅者都用 shared_ptr 管理
// ============================================

// 【语法：#include <iostream>】
// 引入 C++ 标准输入输出库
#include <iostream>

// 【语法：#include <memory>】
// 引入 C++ 智能指针库，提供 std::shared_ptr、std::make_shared 等
#include <memory>

// 【语法：int main() —— 程序入口函数】
int main()
{
    // ==========================================
    // 1. 创建 shared_ptr
    // ==========================================
    // 【语法：std::make_shared<std::string>("...")】
    //   - std::make_shared：在堆上创建对象并返回 shared_ptr（比 new 更安全高效）
    //   - <std::string>：模板参数，指定要创建的对象类型
    //   - "This is a str."：传给 std::string 构造函数的参数
    //
    // 【语法：p1.use_count()】
    //   返回当前指向同一块内存的 shared_ptr 数量（引用计数）
    //
    // 【语法：p1.get()】
    //   返回底层原始指针（裸指针），一般不直接使用
    auto p1 = std::make_shared<std::string>("This is a str.");
    std::cout << "p1 的引用计数为：" << p1.use_count() << "，指向内存的地址为：" << p1.get() << std::endl;

    // ==========================================
    // 2. 拷贝 shared_ptr（引用计数 +1）
    // ==========================================
    // 【语法：auto p2 = p1】
    // 拷贝 shared_ptr，p1 和 p2 指向同一块内存
    // 引用计数从 1 变为 2（p1 和 p2 共享同一对象）
    auto p2 = p1;
    std::cout << "p1 的引用计数为：" << p1.use_count() << "，指向内存的地址为：" << p1.get() << std::endl;
    std::cout << "p2 的引用计数为：" << p2.use_count() << "，指向内存的地址为：" << p2.get() << std::endl;

    // ==========================================
    // 3. 重置 shared_ptr（引用计数 -1）
    // ==========================================
    // 【语法：p1.reset()】
    // 释放 p1 对内存的所有权，引用计数从 2 降为 1
    // 因为 p2 还持有该内存，所以内存不会被释放
    p1.reset(); 
    std::cout << "p1 的引用计数为：" << p1.use_count() << "，指向内存的地址为：" << p1.get() << std::endl;
    std::cout << "p2 的引用计数为：" << p2.use_count() << "，指向内存的地址为：" << p2.get() << std::endl;

    // 【语法：p2->c_str()】
    //   -> 运算符：通过智能指针访问对象的成员（和裸指针用法一样）
    //   c_str()：将 std::string 转换为 C 风格字符串（const char*）
    //   验证 p2 仍然可以正常访问内存中的内容
    std::cout << "p2 指向资源的内容为：" << p2->c_str() << std::endl;
    return 0;
}