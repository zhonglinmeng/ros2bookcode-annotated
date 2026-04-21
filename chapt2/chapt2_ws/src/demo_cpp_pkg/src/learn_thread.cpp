// ============================================
// 文件名：learn_thread.cpp
// 功能：演示 C++ 多线程编程，结合 std::thread、std::bind 和回调函数
// 模拟多线程下载场景：主线程启动多个下载线程，下载完成后通过回调通知
// 这个知识点在 ROS2 中很重要，因为 ROS2 的回调就是在多线程环境中执行的
// ============================================

// 【语法：#include <iostream>】
// 引入 C++ 标准输入输出库
#include <iostream>

// 【语法：#include <thread>】
// 引入 C++ 线程库，提供 std::thread 类，用于创建和管理线程
#include <thread>

// 【语法：#include <chrono>】
// 引入 C++ 时间库，提供 std::chrono::milliseconds 等时间单位
#include <chrono>

// 【语法：#include <functional>】
// 引入 C++ 函数对象库，提供 std::function 和 std::bind
#include <functional>

// 【语法：#include <cpp-httplib/httplib.h>】
// 引入第三方 HTTP 客户端/服务端库，用于发送 HTTP 请求（模拟下载）
#include <cpp-httplib/httplib.h>

// ==========================================
// 【语法：class —— 类定义】
// Download 类：封装下载功能，支持多线程下载 + 回调通知
// ==========================================
class Download
{
public:
    // ==========================================
    // download 函数：在当前线程执行同步下载
    // ==========================================
    // 参数：
    //   - host：服务器地址（如 "http://localhost:8000"）
    //   - path：请求路径（如 "/novel1.txt"）
    //   - callback：下载完成后的回调函数，类型为 std::function
    //     回调接受两个参数：path（路径）和 result（下载内容）
    void download(const std::string &host, const std::string &path, const std::function<void(const std::string &, const std::string &)> &callback)
    {
        // 【语法：std::this_thread::get_id()】
        // 获取当前线程的唯一标识符（线程ID），用于调试多线程程序
        std::cout << "线程ID: " << std::this_thread::get_id() << std::endl;

        // 【语法：httplib::Client client(host)】
        // 创建 HTTP 客户端，连接到指定服务器
        httplib::Client client(host);

        // 【语法：client.Get(path)】
        // 发送 HTTP GET 请求，返回响应对象
        auto response = client.Get(path);

        // 检查响应是否有效且状态码为 200（成功）
        if (response && response->status == 200)
        {
            // 下载成功，调用回调函数，传入路径和响应内容
            callback(path, response->body);
        }
    }

    // ==========================================
    // start_download 函数：启动新线程执行下载
    // ==========================================
    // 和 download 的区别：download 在当前线程执行（阻塞），start_download 在新线程执行（非阻塞）
    void start_download(const std::string &host, const std::string &path, const std::function<void(const std::string &, const std::string &)> &callback)
    {
        // 【语法：std::bind —— 绑定成员函数到对象】
        // 把 Download::download 成员函数绑定到 this（当前对象）
        //   - &Download::download：成员函数地址
        //   - this：绑定到当前对象
        //   - std::placeholders::_1, _2, _3：占位符，表示调用时再传入的参数
        // 绑定后 download_fun 可以像普通函数一样调用
        auto download_fun = std::bind(&Download::download, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3);

        // 【语法：std::thread —— 创建新线程】
        //   - 第一个参数：线程要执行的函数（这里是 bind 绑定后的成员函数）
        //   - 后续参数：传给函数的参数（host, path, callback）
        // 创建后线程立即开始执行
        std::thread download_thread(download_fun, host, path, callback);

        // 【语法：download_thread.detach() —— 分离线程】
        // 将线程从 std::thread 对象分离，让它在后台独立运行
        // 分离后不能再 join()，线程结束时自动释放资源
        // 另一种选择是 join()（等待线程结束），但这里我们不想阻塞主线程
        download_thread.detach();
    }
};

// ==========================================
// main 函数：启动多个下载任务
// ==========================================
int main()
{
    // 创建 Download 对象
    Download download;

    // 【语法：Lambda 表达式 —— 定义下载完成回调】
    //   [ ]：空捕获列表（不捕获外部变量）
    //   (const std::string &path, const std::string &result)：回调参数
    //     - path：下载的文件路径
    //     - result：下载的文件内容
    //   -> void：无返回值
    auto download_finish_callback = [](const std::string &path, const std::string &result) -> void
    {
        // result.length()：获取字符串长度（字节数）
        // result.substr(0, 16)：截取前 16 个字符作为预览
        std::cout << "下载完成：" << path << " 共：" << result.length() << "字，内容为：" << result.substr(0, 16) << std::endl;
    };

    // 同时启动 3 个下载任务，每个在新线程中执行
    // 因为用了 detach()，三个下载互不阻塞，并发执行
    download.start_download("http://localhost:8000", "/novel1.txt", download_finish_callback);
    download.start_download("http://localhost:8000", "/novel2.txt", download_finish_callback);
    download.start_download("http://localhost:8000", "/novel3.txt", download_finish_callback);

    // 【语法：std::this_thread::sleep_for —— 让当前线程休眠】
    // 主线程等待 10 秒，给下载线程足够的时间完成
    //   - std::chrono::milliseconds(1000 * 10)：10 秒的时间间隔
    // 如果不等待，主线程结束后整个程序就退出了，下载线程也会被终止
    std::this_thread::sleep_for(std::chrono::milliseconds(1000 * 10));
    return 0;
}