// ============================================
// 文件名：learn_function.cpp
// 功能：演示 C++ 中三种函数的写法，以及如何用 std::function 统一管理它们
// 这个知识点在 ROS2 中非常重要！因为 ROS2 的订阅回调就是用这种方式工作的
// ============================================

// 【语法：#include <iostream>】
// 引入 C++ 标准输入输出库，提供 std::cout（输出到终端）和 std::endl（换行）
#include <iostream>

// 【语法：#include <functional>】
// 引入 C++ 函数对象库，提供 std::function 和 std::bind
// std::function：可以把任何可调用的东西（函数、lambda、成员函数）包装成统一的对象
// std::bind：可以把成员函数绑定到某个对象上
#include <functional>

// ==========================================
// 第 1 种：自由函数（也叫普通函数/全局函数）
// ==========================================
// 【语法：自由函数】
// 不属于任何类，直接写在全局作用域的函数
// 任何地方都可以调用，只要声明了就行
//
// 参数：const std::string &file_name
//   - const std::string &：const 引用传递（只读、不复制、高效）
//   - 这是 C++ 传字符串参数的最佳实践
void save_with_free_fun(const std::string &file_name)
{
    // 【语法：std::cout << ... << std::endl】
    // C++ 的标准输出方式，类似 Python 的 print()
    //   - std::cout：标准输出流（终端）
    //   - <<：流插入运算符，把右边的内容"倒进"左边的流里
    //   - std::endl：换行 + 刷新缓冲区（立即输出）
    std::cout << "调用了自由函数，保存:" << file_name << std::endl;
}


// ==========================================
// 第 2 种：成员函数（属于类的函数）
// ==========================================
// 【语法：class —— 类定义】
class FileSave
{
public:
    // 【语法：成员函数】
    // 和自由函数的区别：它属于 FileSave 类
    // 必须通过 FileSave 的对象来调用，比如 file_save.save_with_member_fun("xxx")
    // 成员函数内部可以访问类的 private 成员变量（这个类没有，所以没体现）
    void save_with_member_fun(const std::string &file_name)
    {
        std::cout << "调用了成员方法，保存:" << file_name << std::endl;
    };
};


// ==========================================
// main 函数：演示三种函数的统一调用
// ==========================================
int main()
{
    // 【语法：创建对象（栈上创建）】
    // FileSave file_save;  → 在栈上创建对象
    // 和之前的 std::make_shared 不同：
    //   - 栈上创建：函数结束时自动销毁，不需要智能指针
    //   - 堆上创建（make_shared）：需要智能指针管理生命周期
    // 对于简单、临时的对象，栈上创建更方便
    FileSave file_save;

    // ==========================================
    // 第 3 种：Lambda 函数（匿名函数）
    // ==========================================
    // 【语法：Lambda 表达式】
    // Lambda 就是一个"没有名字的函数"，直接写在代码里
    // 完整语法：[捕获列表](参数列表) -> 返回类型 { 函数体 }
    //
    // 逐个拆解：
    //   []           —— 捕获列表：声明需要从外部"捕获"哪些变量
    //                   [] 空的 = 不捕获任何外部变量
    //                   [=] = 按值捕获所有外部变量（复制一份）
    //                   [&] = 按引用捕获所有外部变量（直接用原来的）
    //   (const std::string &file_name) —— 参数列表，和普通函数一样
    //   -> void      —— 返回类型，void 表示没有返回值（可以省略让编译器推导）
    //   { ... }      —— 函数体，和普通函数一样
    auto save_with_lambda_fun = [](const std::string &file_name) -> void
    {
        std::cout << "调用了Lambda 函数，保存:" << file_name << std::endl;
    };
    // auto：编译器自动推导类型，这里 save_with_lambda_fun 的类型是一个
    //       编译器生成的匿名类（每个 lambda 都对应一个唯一的匿名类）

    // ==========================================
    // 【核心语法：std::function —— 统一包装三种函数】
    // ==========================================
    // std::function 可以把任何"可调用的东西"包装成统一的类型
    // 这样不管原来是自由函数、成员函数还是 lambda，都可以用同一种方式调用
    //
    // 语法：std::function<返回类型(参数类型列表)>
    //   void(const std::string &) 表示：返回 void，接受一个 const std::string& 参数
    //
    // 这在 ROS2 中非常关键！比如订阅话题的回调：
    //   rclcpp::Subscription<std_msgs::msg::String>::SharedPtr sub =
    //       node->create_subscription<std_msgs::msg::String>(
    //           "topic", 10,
    //           std::bind(&MyNode::topic_callback, this, std::placeholders::_1));
    //   ↑ 就是用 std::function + std::bind 把成员函数包装成回调

    // 【用法 1：包装自由函数】
    // 直接赋值就行，自由函数不需要特殊处理
    std::function<void(const std::string &)> save1 = save_with_free_fun; 

    // 【用法 2：包装 Lambda 函数】
    // Lambda 也可以直接赋值
    std::function<void(const std::string &)> save2 = save_with_lambda_fun;

    // 【用法 3：包装成员函数 —— 需要 std::bind】
    // 成员函数不能直接赋值给 std::function，因为它需要一个对象才能调用
    // std::bind 的作用：把"成员函数 + 对象"绑定在一起，变成一个可调用的东西
    //
    // 语法拆解：
    //   std::bind(
    //       &FileSave::save_with_member_fun,  // 成员函数地址（用 & 取地址）
    //       &file_save,                        // 绑定到哪个对象（用 & 取地址）
    //       std::placeholders::_1              // 占位符：表示"第一个参数留给调用时传"
    //   )
    //   - &FileSave::save_with_member_fun：成员函数的地址
    //     （成员函数必须用 类名::函数名 的方式取地址）
    //   - &file_save：绑定到 file_save 这个对象
    //   - std::placeholders::_1：占位符
    //     因为 save_with_member_fun 需要一个参数 file_name
    //     _1 表示"这个参数先空着，等调用 save3("file.txt") 时再传进去"
    std::function<void(const std::string &)> save3 = 
        std::bind(&FileSave::save_with_member_fun, &file_save, std::placeholders::_1);

    // 【统一调用】
    // 不管原来是自由函数、lambda 还是成员函数
    // 包装成 std::function 后，调用方式完全一样：saveX("file.txt")
    save1("file.txt");  // 调用自由函数
    save2("file.txt");  // 调用 lambda
    save3("file.txt");  // 调用成员函数（通过 bind 绑定的）

    return 0;
}

#include <functional>

void save_with_free_fun(const std::string &file_name)
{
    std::cout << "调用了自由函数，保存:" << file_name << std::endl;
}


class FileSave
{
public:
    void save_with_member_fun(const std::string &file_name)
    {
        std::cout << "调用了成员方法，保存:" << file_name << std::endl;
    };
};


int main()
{
    FileSave file_save;
  	auto save_with_lambda_fun = [](const std::string &file_name) -> void
    {
        std::cout << "调用了Lambda 函数，保存:" << file_name << std::endl;
    };
    // 将自由函数放进function对象中
    std::function<void(const std::string &)> save1 = save_with_free_fun; 
    // 将Lambda函数放入function对象中
    std::function<void(const std::string &)> save2 = save_with_lambda_fun;
    // 将成员方法放入function对象中
    std::function<void(const std::string &)> save3 = std::bind(&FileSave::save_with_member_fun, &file_save, std::placeholders::_1);
    // 无论哪种函数都可以使用统一的调用方式
    save1("file.txt");
    save2("file.txt");
    save3("file.txt");
    return 0;
}
