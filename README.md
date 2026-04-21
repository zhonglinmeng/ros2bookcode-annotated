# ROS 2 机器人开发：从入门到实践 —— 带详细中文注释版

> 本项目是《ROS 2机器人开发：从入门到实践》书籍配套代码的**注释增强版**，在原书代码基础上添加了详细的中文注释，标注了每个语法知识点，方便初学者理解。

![](./image/book.jpg)

---

## 📖 注释说明

本仓库在原书代码基础上，为所有核心 C++ 源文件添加了统一风格的中文注释：

- **文件头注释**：说明文件名、功能、涉及的知识点
- **语法标注**：使用 `【语法：xxx】` 标记每个重要的 C++/ROS2 语法点
- **分段注释**：使用 `==========` 分隔线划分代码逻辑段
- **行内注释**：解释关键代码的含义和作用

共为 **27 个核心 C++ 文件**添加了 **1948 行注释**，覆盖第1章到第10章。

---

## 📚 各章节内容介绍

### 第1章 ROS2 入门介绍

| 文件 | 说明 |
|------|------|
| `chapt1/hello_world.cpp` | C++ 最简单的 Hello World 程序，验证开发环境 |

**核心知识点**：`#include`、`std::cout`、`main()` 函数

---

### 第2章 C++ 基础与 ROS2 节点编程

| 文件 | 说明 |
|------|------|
| `chapt2/chapt2_ws/src/demo_cpp_pkg/src/learn_function.cpp` | C++ 函数定义与调用（已有注释） |
| `chapt2/chapt2_ws/src/demo_cpp_pkg/src/cpp_node.cpp` | ROS2 最小 C++ 节点 |
| `chapt2/chapt2_ws/src/demo_cpp_pkg/src/learn_auto.cpp` | `auto` 自动类型推导 |
| `chapt2/chapt2_ws/src/demo_cpp_pkg/src/learn_lambda.cpp` | Lambda 表达式与捕获列表 |
| `chapt2/chapt2_ws/src/demo_cpp_pkg/src/learn_shared_ptr.cpp` | `std::shared_ptr` 共享智能指针 |
| `chapt2/chapt2_ws/src/demo_cpp_pkg/src/learn_thread.cpp` | 多线程 `std::thread`、`std::bind`、回调函数 |
| `chapt2/chapt2_ws/src/demo_cpp_pkg/src/person_node.cpp` | 继承 `rclcpp::Node` 创建自定义节点类 |
| `chapt2/ros2_cpp_node.cpp` | ROS2 最小节点（独立版本） |

**核心知识点**：C++11 新特性（auto、lambda、智能指针）、多线程编程、ROS2 节点创建与生命周期

---

### 第3章 ROS2 话题（Topic）通信

| 文件 | 说明 |
|------|------|
| `chapt3/topic_ws/src/demo_cpp_topic/src/turtle_circle.cpp` | 发布者示例：定时发布速度指令让海龟做圆周运动 |
| `chapt3/topic_ws/src/demo_cpp_topic/src/turtle_control.cpp` | 发布者+订阅者：订阅海龟位姿，P控制器计算速度指令 |
| `chapt3/topic_practice_ws/src/status_display/src/hello_qt.cpp` | Qt Hello World：创建带标签的窗口 |
| `chapt3/topic_practice_ws/src/status_display/src/sys_status_display.cpp` | ROS2+Qt 融合：订阅系统状态话题并用 Qt 窗口实时显示 |

**核心知识点**：`create_publisher`、`create_subscription`、`create_wall_timer`、`std::bind`、Qt 界面编程、多线程运行 ROS2+Qt

---

### 第4章 ROS2 服务（Service）与参数（Parameter）

| 文件 | 说明 |
|------|------|
| `chapt4/chapt4_ws/src/demo_cpp_service/src/patrol_client.cpp` | 服务客户端：定时发送巡逻请求，远程修改服务端参数 |
| `chapt4/chapt4_ws/src/demo_cpp_service/src/turtle_control.cpp` | 服务端+参数管理：巡逻服务端，支持动态参数修改 |

**核心知识点**：`create_client`、`create_service`、`async_send_request`、`declare_parameter`、`add_on_set_parameters_callback`、参数远程修改

---

### 第5章 ROS2 坐标变换（TF2）

| 文件 | 说明 |
|------|------|
| `chapt5/chapt5_ws/src/demo_cpp_tf/src/dynamic_tf_broadcaster.cpp` | 动态 TF 广播器：定时发布 map→base_link 变换 |
| `chapt5/chapt5_ws/src/demo_cpp_tf/src/static_tf_broadcaster.cpp` | 静态 TF 广播器：发布一次 map→target_point 变换 |
| `chapt5/chapt5_ws/src/demo_cpp_tf/src/tf_listener.cpp` | TF 监听器：定时查询并打印坐标变换 |

**核心知识点**：`TransformBroadcaster`、`StaticTransformBroadcaster`、`Buffer`+`TransformListener`、四元数与欧拉角转换、`lookupTransform`

---

### 第6章 机器人建模与仿真

| 目录 | 说明 |
|------|------|
| `chapt6/chapt6_ws/src/fishbot_description/urdf/` | URDF/Xacro 机器人模型文件 |
| `chapt6/chapt6_ws/src/fishbot_description/launch/` | RViz 可视化与 Gazebo 仿真启动文件 |
| `chapt6/chapt6_ws/src/fishbot_description/world/` | Gazebo 仿真世界文件 |
| `chapt6/chapt6_ws/src/fishbot_description/config/` | ros2_controller 配置文件 |

**核心知识点**：URDF 机器人描述、Xacro 宏定义、Gazebo 仿真插件（激光雷达/IMU/摄像头）、ros2_control

---

### 第7章 ROS2 导航（Nav2）

| 文件/目录 | 说明 |
|------|------|
| `chapt7/chapt7_ws/src/fishbot_application_cpp/src/nav2pose.cpp` | Action 客户端：发送 NavigateToPose 导航目标 |
| `chapt7/chapt7_ws/src/fishbot_navigation2/` | Nav2 导航配置（参数、地图、启动文件） |
| `chapt7/chapt7_ws/src/autopatrol_robot/` | 自动巡逻机器人（Python） |
| `chapt7/chapt7_ws/src/fishbot_application/` | 导航应用工具集（Python） |

**核心知识点**：`rclcpp_action::Client`、NavigateToPose Action、Nav2 参数配置、SLAM 建图、路径跟随

---

### 第8章 Nav2 自定义插件与 pluginlib

| 文件 | 说明 |
|------|------|
| `chapt8/chapt8_ws/src/nav2_custom_controller/src/custom_controller.cpp` | 自定义控制器插件：角度对齐+直行控制策略 |
| `chapt8/chapt8_ws/src/nav2_custom_planner/src/nav2_custom_planner.cpp` | 自定义规划器插件：直线插值规划+障碍物检测 |
| `chapt8/chapt8_ws/src/fishbot_application_cpp/src/nav2pose.cpp` | Action 客户端（同 chapt7） |
| `chapt8/learn_pluginlib/src/motion_control_system/src/spin_motion_controller.cpp` | pluginlib 插件实现：旋转运动控制器 |
| `chapt8/learn_pluginlib/src/motion_control_system/src/test_plugin.cpp` | pluginlib 插件加载器：动态加载插件 |

**核心知识点**：`nav2_core::Controller` 接口、`nav2_core::GlobalPlanner` 接口、`PLUGINLIB_EXPORT_CLASS` 注册宏、`pluginlib::ClassLoader` 动态加载、costmap 障碍物检测

---

### 第9章 真机实战

| 文件 | 说明 |
|------|------|
| `chapt9/fishbot_ws/src/fishbot_bringup/src/odom2tf.cpp` | 里程计→TF 桥接节点：将 Odometry 话题转为 TF 变换 |

**核心知识点**：`nav_msgs::msg::Odometry`、`SensorDataQoS`、真机底盘驱动接入、里程计数据转换

---

### 第10章 ROS2 进阶

| 文件 | 说明 |
|------|------|
| `chapt10/chapt10_ws/src/learn_compose/src/intra_process_pubsub.cpp` | 进程内通信：同一进程运行 Talker+Listener，零拷贝 |
| `chapt10/chapt10_ws/src/learn_compose/src/talker.cpp` | 组件化 Talker：UniquePtr 发布 + 组件注册 |
| `chapt10/chapt10_ws/src/learn_compose/src/listener.cpp` | 组件化 Listener：UniquePtr 接收 + 内存地址验证 |
| `chapt10/chapt10_ws/src/learn_dds_cpp/src/shm_pub.cpp` | Loaned Message：租借消息机制实现零拷贝发布 |
| `chapt10/chapt10_ws/src/learn_executor_cpp/src/learn_executor.cpp` | 执行器与回调组：多线程执行器 + 互斥回调组 |
| `chapt10/chapt10_ws/src/learn_lifecyclenode_cpp/src/learn_lifecyclenode.cpp` | 生命周期节点：状态机（配置/激活/失活/关闭） |
| `chapt10/chapt10_ws/src/learn_message_filter_cpp/src/timesync_test.cpp` | 消息过滤器：IMU+Odometry 时间同步 |
| `chapt10/chapt10_ws/src/learn_qos_cpp/src/reliability_test.cpp` | QoS 配置：可靠性/持久性/历史记录/截止时间 |

**核心知识点**：进程内通信、组件化节点、Loaned Message、执行器（Single/MultiThreaded）、回调组、生命周期节点、消息过滤器、QoS 策略

---

## 🔗 相关链接

- 📕 原书仓库：[fishros/ros2bookcode](https://github.com/fishros/ros2bookcode)
- 👤 原书作者：[小鱼 (Fish)](https://github.com/fishros)
- 📝 本注释版仓库：[zhonglinmeng/ros2bookcode-annotated](https://github.com/zhonglinmeng/ros2bookcode-annotated)

---

## 📜 许可证

本项目遵循原书代码的许可证。