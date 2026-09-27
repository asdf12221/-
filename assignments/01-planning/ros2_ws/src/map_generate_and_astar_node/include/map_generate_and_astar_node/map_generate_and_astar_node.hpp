#ifndef MAP_GENERATE_AND_ASTAR_NODE_HPP_
#define MAP_GENERATE_AND_ASTAR_NODE_HPP_

#include "rclcpp/rclcpp.hpp"
#include "nav_msgs/msg/path.hpp"
#include "visualization_msgs/msg/marker.hpp"

#include <vector>
#include <map>
#include <queue>
#include <cmath>
#include <algorithm>
#include <sstream>
#include <chrono> // 引入 chrono

//a*节点结构体
struct AStarNode {
    int x, y;
    double g, h, f;
    AStarNode* parent;

    AStarNode(int x, int y, double g_cost = 0.0, double h_cost = 0.0, AStarNode* p = nullptr); // NULL 替换为 nullptr
    //让我看看你的坐标
    std::pair<int, int> show_pair() const;
};

//比较优先级
struct ComparF {
    bool operator()(const AStarNode* a, const AStarNode* b) const; 
};

//八个方向移动和代价
struct Movement {
    int dx, dy;
    double cost;
};

const std::vector<Movement> movements = {
    {1, 0, 1.0},
    {-1, 0, 1.0},
    {0, 1, 1.0},
    {0, -1, 1.0},
    {1, 1, std::sqrt(2)},
    {1, -1, std::sqrt(2)},
    {-1, 1, std::sqrt(2)},
    {-1, -1, std::sqrt(2)}
};

//核心节点类
class AStarPlanner : public rclcpp::Node {
public:
    AStarPlanner();
    ~AStarPlanner();

private:
    rclcpp::Publisher<nav_msgs::msg::Path>::SharedPtr path_pub_;
    rclcpp::Publisher<visualization_msgs::msg::Marker>::SharedPtr map_marker_pub_;
    rclcpp::Publisher<visualization_msgs::msg::Marker>::SharedPtr boundary_pub_;
    //定时器
    rclcpp::TimerBase::SharedPtr timer_;
    //地图
    const int map_rows_ = 20;
    const int map_cols_ = 20;
    std::vector<std::vector<int>> map_;
    const int start_x_ = 0, start_y_ = 0;
    const int end_x_ = 19, end_y_ = 19;
    //记录所有节点，释放内存
    std::vector<AStarNode*> all_nodes_;
    //初始化地图
    void initialize_map();
    //发布（包括网格、边界和路径）
    void publish_map_marker(const std::vector<AStarNode*>& path);
    void publish_map_boundary();
    //修正：确保这里使用 AStarNode*
    void publish_path(const std::vector<AStarNode*>& path); 

    //a*算法实现
    std::vector<AStarNode*> a_star_search();
    //回溯示踪
    std::vector<AStarNode*> reconstruct_path(AStarNode* end_node);
    //启发函数（对角距离）
    double heuristic(int x1, int y1, int x2, int y2);
    //判断这格能不能走
    bool is_valid(int x, int y);
    //开干！
    void run_planner_and_publisher();
};

#endif // MAP_GENERATE_AND_ASTAR_NODE_HPP_