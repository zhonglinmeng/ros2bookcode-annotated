// ============================================
// 文件名：patrol_client.cpp
// 功能：演示 ROS2 服务（Service）通信 —— 客户端（Client）
// 定时发送巡逻请求到服务端，并动态修改服务端参数
// 涉及知识点：Service Client、Parameter、异步请求、回调
// ============================================

// 【语法：#include <chrono>】
// 引入 C++ 时间库，用于定时器和超时设置
#include <chrono>

// 【语法：#include <cstdlib>】
// 引入 C 标准库，提供 rand() 和 srand() 随机数函数
#include <cstdlib>

// 【语法：#include <ctime>】
// 引入 C 时间库，提供 time() 函数，用于初始化随机数种子
#include <ctime>

// 【语法：#include "rclcpp/rclcpp.hpp"】
// 引入 ROS2 的 C++ 客户端库
#include "rclcpp/rclcpp.hpp"

// 【语法：#include "chapt4_interfaces/srv/patrol.hpp"】
// 引入自定义的 Patrol 服务消息类型
//   - Request：包含 target_x, target_y（目标巡逻点）
//   - Response：包含 result（SUCCESS 或 FAIL）
#include "chapt4_interfaces/srv/patrol.hpp"

// 【语法：#include "rcl_interfaces/msg/parameter.hpp"】
// 引入 ROS2 参数消息类型，用于动态修改节点参数
#include "rcl_interfaces/msg/parameter.hpp"

// 【语法：#include "rcl_interfaces/msg/parameter_value.hpp"】
// 引入参数值消息类型，用于设置参数的值和类型
#include "rcl_interfaces/msg/parameter_value.hpp"

// 【语法：#include "rcl_interfaces/msg/parameter_type.hpp"】
// 引入参数类型枚举，如 PARAMETER_DOUBLE、PARAMETER_INT 等
#include "rcl_interfaces/msg/parameter_type.hpp"

// 【语法：#include "rcl_interfaces/srv/set_parameters.hpp"】
// 引入设置参数的服务消息类型，用于远程修改其他节点的参数
#include "rcl_interfaces/srv/set_parameters.hpp"

// 【语法：using namespace std::chrono_literals】
// 使用时间字面量，如 10s、1s
using namespace std::chrono_literals;

// 【语法：using 别名 —— 简化类型名称】
using Patrol = chapt4_interfaces::srv::Patrol;
using SetP = rcl_interfaces::srv::SetParameters;

class PatrolClient : public rclcpp::Node
{
public:
  PatrolClient() : Node("patrol_client")
  {
    // 创建服务客户端，用于向 "patrol" 服务发送请求
    patrol_client_ = this->create_client<Patrol>("patrol");

    // 创建定时器，每 10 秒发送一次巡逻请求
    timer_ = this->create_wall_timer(10s, std::bind(&PatrolClient::timer_callback, this));

    // 初始化随机数种子，使用当前时间作为种子
    // 这样每次运行程序产生的随机数序列不同
    srand(time(NULL));
  }

  // ==========================================
  // update_server_param_k：远程修改服务端的参数 k
  // ==========================================
  // 参数：k —— 要设置的新值
  // 功能：通过 ROS2 的参数服务远程修改另一个节点的参数
  void update_server_param_k(double k)
  {
    // 1.创建一个参数对象
    auto param = rcl_interfaces::msg::Parameter();
    param.name = "k";  // 参数名称

    // 2.创建参数值对象并赋值
    auto param_value = rcl_interfaces::msg::ParameterValue();
    param_value.type = rcl_interfaces::msg::ParameterType::PARAMETER_DOUBLE;  // 类型：double
    param_value.double_value = k;  // 值
    param.value = param_value;

    // 3.请求更新参数并处理
    auto response = call_set_parameters(param);
    if (response == nullptr)
    {
      RCLCPP_WARN(this->get_logger(), "参数修改失败");
      return;
    }
    else
    {
      // 遍历响应中的每个结果
      for (auto result : response->results)
      {
        if (result.successful)
        {
          RCLCPP_INFO(this->get_logger(), "参数k 已修改为：%f", k);
        }
        else
        {
          RCLCPP_WARN(this->get_logger(), "参数k 失败原因：%s", result.reason.c_str());
        }
      }
    }
  }

  // ==========================================
  // call_set_parameters：调用参数设置服务
  // ==========================================
  // 参数：parameter —— 要设置的参数
  // 返回：服务响应的共享指针，失败返回 nullptr
  std::shared_ptr<SetP::Response> call_set_parameters(
      rcl_interfaces::msg::Parameter &parameter)
  {
    // 1. 创建客户端等待服务上线
    // ROS2 节点默认提供 /节点名/set_parameters 服务，用于远程修改参数
    auto param_client = this->create_client<SetP>(
        "/turtle_controller/set_parameters");

    // 阻塞等待服务端上线，超时返回 false
    while (!param_client->wait_for_service(std::chrono::seconds(1)))
    {
      if (!rclcpp::ok())
      {
        RCLCPP_ERROR(this->get_logger(), "等待服务的过程中被打断...");
        return nullptr;
      }
      RCLCPP_INFO(this->get_logger(), "等待参数设置服务端上线中");
    }

    // 2. 创建请求对象
    auto request = std::make_shared<SetP::Request>();
    request->parameters.push_back(parameter);  // 将参数添加到请求中

    // 3. 异步调用、等待并返回响应结果
    // 异步发送服务请求，返回 future 对象
    auto future = param_client->async_send_request(request);

    // 阻塞等待异步操作完成
    rclcpp::spin_until_future_complete(this->get_node_base_interface(), future);

    // 获取异步操作的结果
    auto response = future.get();
    return response;
  }

  // ==========================================
  // timer_callback：定时器回调，发送巡逻请求
  // ==========================================
  void timer_callback()
  {
    // 1.等待服务端上线
    while (!patrol_client_->wait_for_service(1s))
    {
      // 等待时检测rclcpp的状态
      if (!rclcpp::ok())
      {
        RCLCPP_ERROR(this->get_logger(), "等待服务的过程中被打断...");
        return;
      }
      RCLCPP_INFO(this->get_logger(), "等待服务端上线中");
    }

    // 2.构造请求
    auto request = std::make_shared<Patrol::Request>();
    // 生成 0~14 的随机整数作为目标巡逻点
    request->target_x = rand() % 15;
    request->target_y = rand() % 15;
    RCLCPP_INFO(this->get_logger(), "请求巡逻：(%f,%f)", request->target_x, request->target_y);

    // 3.发送异步请求，然后等待返回，返回时调用回调函数
    // 异步发送请求，服务端响应后自动调用回调
    //   - rclcpp::Client<Patrol>::SharedFuture：异步结果的共享 future
    patrol_client_->async_send_request(
        request,
        [&](rclcpp::Client<Patrol>::SharedFuture result_future) -> void
        {
          // 获取服务端的响应
          auto response = result_future.get();
          if (response->result == Patrol::Response::SUCCESS)
          {
            RCLCPP_INFO(this->get_logger(), "目标点处理成功");
          }
          else if (response->result == Patrol::Response::FAIL)
          {
            RCLCPP_INFO(this->get_logger(), "目标点处理失败");
          }
        });
  }

private:
  rclcpp::TimerBase::SharedPtr timer_;  // 定时器
  rclcpp::Client<Patrol>::SharedPtr patrol_client_;  // 巡逻服务客户端
};

// ==========================================
// main 函数
// ==========================================
int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<PatrolClient>();
  // 启动时修改服务端的参数 k 为 1.5
  node->update_server_param_k(1.5);
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}