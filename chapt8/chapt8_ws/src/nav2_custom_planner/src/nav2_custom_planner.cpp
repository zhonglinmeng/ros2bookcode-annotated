// ============================================
// 文件名：nav2_custom_planner.cpp
// 功能：Nav2 自定义全局规划器插件 —— 实现简单的直线插值规划
// 继承 nav2_core::GlobalPlanner 接口，在起点和终点之间生成直线路径
// 涉及知识点：Nav2 插件机制、costmap 障碍物检测、pluginlib
// ============================================

// 【语法：#include "nav2_util/node_utils.hpp"】
// 引入 Nav2 节点工具库，提供参数声明辅助函数
#include "nav2_util/node_utils.hpp"

#include <cmath>
#include <memory>
#include <string>

// 【语法：#include "nav2_core/exceptions.hpp"】
// 引入 Nav2 核心异常类
#include "nav2_core/exceptions.hpp"

// 【语法：#include "nav2_custom_planner/nav2_custom_planner.hpp"】
// 引入自定义规划器的头文件（包含类声明）
#include "nav2_custom_planner/nav2_custom_planner.hpp"

// 【语法：namespace —— 命名空间】
namespace nav2_custom_planner
{

    // ==========================================
    // configure：插件配置函数（生命周期：配置阶段）
    // ==========================================
    void CustomPlanner::configure(
        const rclcpp_lifecycle::LifecycleNode::WeakPtr &parent, std::string name,
        std::shared_ptr<tf2_ros::Buffer> tf,
        std::shared_ptr<nav2_costmap_2d::Costmap2DROS> costmap_ros)
    {
        tf_ = tf;
        // 【语法：parent.lock()】将弱指针提升为共享指针
        node_ = parent.lock();
        name_ = name;
        // 获取底层代价地图指针，用于后续障碍物检测
        costmap_ = costmap_ros->getCostmap();
        // 获取全局坐标系名称（如 "map"）
        global_frame_ = costmap_ros->getGlobalFrameID();

        // 声明并获取插值分辨率参数
        // interpolation_resolution_：路径点之间的间距（米），越小路径越精细
        nav2_util::declare_parameter_if_not_declared(
            node_, name_ + ".interpolation_resolution", rclcpp::ParameterValue(0.1));
        node_->get_parameter(name_ + ".interpolation_resolution",
                             interpolation_resolution_);
    }

    // ==========================================
    // 生命周期管理函数
    // ==========================================
    void CustomPlanner::cleanup()
    {
        RCLCPP_INFO(node_->get_logger(), "正在清理类型为 CustomPlanner 的插件 %s",
                    name_.c_str());
    }

    void CustomPlanner::activate()
    {
        RCLCPP_INFO(node_->get_logger(), "正在激活类型为 CustomPlanner 的插件 %s",
                    name_.c_str());
    }

    void CustomPlanner::deactivate()
    {
        RCLCPP_INFO(node_->get_logger(), "正在停用类型为 CustomPlanner 的插件 %s",
                    name_.c_str());
    }

    // ==========================================
    // createPlan：核心函数 —— 创建全局路径
    // ==========================================
    // 参数：
    //   - start：起始位姿
    //   - goal：目标位姿
    // 返回：nav_msgs::msg::Path 全局路径
    nav_msgs::msg::Path
    CustomPlanner::createPlan(const geometry_msgs::msg::PoseStamped &start,
                              const geometry_msgs::msg::PoseStamped &goal)
    {
        // 1.声明并初始化 global_path
        nav_msgs::msg::Path global_path;
        global_path.poses.clear();
        global_path.header.stamp = node_->now();
        global_path.header.frame_id = global_frame_;

        // 2.检查目标和起始状态是否在全局坐标系中
        if (start.header.frame_id != global_frame_)
        {
            RCLCPP_ERROR(node_->get_logger(), "规划器仅接受来自 %s 坐标系的起始位置",
                         global_frame_.c_str());
            return global_path;
        }

        if (goal.header.frame_id != global_frame_)
        {
            RCLCPP_INFO(node_->get_logger(), "规划器仅接受来自 %s 坐标系的目标位置",
                        global_frame_.c_str());
            return global_path;
        }

        // 3.计算插值分辨率下的循环次数和步进值
        // 【语法：std::hypot(x, y) —— 计算直角三角形的斜边长度】
        // 等价于 sqrt(x*x + y*y)，但数值稳定性更好
        int total_number_of_loop =
            std::hypot(goal.pose.position.x - start.pose.position.x,
                       goal.pose.position.y - start.pose.position.y) /
            interpolation_resolution_;

        // 计算每个插值步的 x 和 y 增量
        double x_increment =
            (goal.pose.position.x - start.pose.position.x) / total_number_of_loop;
        double y_increment =
            (goal.pose.position.y - start.pose.position.y) / total_number_of_loop;

        // 4. 生成路径：从起点到终点，按插值分辨率逐步生成路径点
        for (int i = 0; i < total_number_of_loop; ++i)
        {
            geometry_msgs::msg::PoseStamped pose; // 生成一个路径点
            pose.pose.position.x = start.pose.position.x + x_increment * i;
            pose.pose.position.y = start.pose.position.y + y_increment * i;
            pose.pose.position.z = 0.0;
            pose.header.stamp = node_->now();
            pose.header.frame_id = global_frame_;
            global_path.poses.push_back(pose);  // 将路径点添加到路径中
        }

        // 5.使用 costmap 检查该条路径是否经过障碍物
        for (geometry_msgs::msg::PoseStamped pose : global_path.poses)
        {
            unsigned int mx, my; // 栅格坐标
            // 【语法：costmap_->worldToMap(wx, wy, mx, my)】
            // 将世界坐标转换为代价地图的栅格坐标
            if (costmap_->worldToMap(pose.pose.position.x, pose.pose.position.y, mx, my))
            {
                // 【语法：costmap_->getCost(mx, my)】
                // 获取栅格的代价值
                unsigned char cost = costmap_->getCost(mx, my);
                // LETHAL_OBSTACLE（255）表示致命障碍物，机器人无法通过
                if (cost == nav2_costmap_2d::LETHAL_OBSTACLE)
                {
                    RCLCPP_WARN(node_->get_logger(),"在(%f,%f)检测到致命障碍物，规划失败。",
                        pose.pose.position.x, pose.pose.position.y);
                    throw nav2_core::PlannerException(
                        "无法创建目标规划: " + std::to_string(goal.pose.position.x) + "," +
                        std::to_string(goal.pose.position.y));
                }
            }
        }

        // 6.收尾，将目标点作为路径的最后一个点并返回路径
        geometry_msgs::msg::PoseStamped goal_pose = goal;
        goal_pose.header.stamp = node_->now();
        goal_pose.header.frame_id = global_frame_;
        global_path.poses.push_back(goal_pose);
        return global_path;
    }

} // namespace nav2_custom_planner

// ==========================================
// 【语法：PLUGINLIB_EXPORT_CLASS —— 插件注册宏】
// 将 CustomPlanner 类注册为 nav2_core::GlobalPlanner 类型的插件
// ==========================================
#include "pluginlib/class_list_macros.hpp"
PLUGINLIB_EXPORT_CLASS(nav2_custom_planner::CustomPlanner,
                       nav2_core::GlobalPlanner)