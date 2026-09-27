#include "map_generate_and_astar_node/map_generate_and_astar_node.hpp"

using namespace std::chrono_literals;

//地图长这样
const std::vector<std::string> map = {
    "0 0 0 0 1 0 0 1 0 0 0 1 1 0 1 1 0 0 0 0", 
    "0 1 1 0 1 0 0 1 0 1 0 0 0 0 1 1 0 1 1 1",
    "1 0 1 0 1 1 0 0 0 0 1 0 0 1 0 0 1 1 0 0",
    "0 0 0 0 1 0 0 0 1 0 0 0 0 0 1 0 0 0 0 0",
    "0 1 0 1 0 0 0 1 0 0 0 1 0 0 1 0 0 0 1 1",
    "1 0 0 0 0 1 0 0 0 0 0 1 0 1 0 0 0 1 0 0",
    "1 0 1 1 0 1 0 0 1 1 1 0 1 0 0 1 0 1 0 0",
    "0 0 0 0 0 1 1 0 0 0 1 1 0 1 1 0 0 0 0 0",
    "0 0 0 0 1 1 0 0 0 0 0 0 1 0 0 0 1 0 1 0",
    "0 0 1 0 0 0 1 0 0 0 0 1 0 1 0 1 1 1 1 0",
    "1 1 0 0 1 0 0 0 0 0 0 0 0 1 0 0 0 0 1 1",
    "1 0 0 0 0 1 0 0 0 1 1 0 0 1 0 0 0 0 1 0",
    "0 0 1 1 0 0 1 0 0 0 0 0 0 1 0 0 1 1 0 0",
    "1 1 1 0 1 0 0 0 0 0 0 1 0 0 1 1 1 0 0 0",
    "0 0 0 0 0 1 0 1 0 0 1 0 0 0 0 0 0 1 1 0",
    "1 0 0 1 1 0 1 1 0 0 0 1 0 1 0 0 1 0 0 0",
    "1 1 0 0 0 1 1 0 0 0 0 0 0 0 0 0 0 1 0 1",
    "0 1 0 0 0 1 0 0 1 0 0 0 0 0 0 1 1 1 0 1",
    "0 1 0 1 1 1 1 0 1 0 0 0 1 0 0 1 0 0 0 1",
    "1 0 0 0 0 0 1 0 0 0 0 1 1 0 0 0 0 1 0 0" 
};

//a*节点结构体实现
AStarNode::AStarNode(int x_init, int y_init, double g_cost, double h_cost, AStarNode* p) :
    x(x_init),
    y(y_init),
    g(g_cost),
    h(h_cost),
    f(g_cost + h_cost),
    parent(p) 
{
}

//让我看看你的坐标
std::pair<int, int> AStarNode::show_pair() const { 
    return {this->x, this->y};
}

//比较两个f的值（利用重载（））
bool ComparF::operator()(const AStarNode* a, const AStarNode* b) const { 
    return a->f > b->f;
}

//构造函数
AStarPlanner::AStarPlanner() : rclcpp::Node("astar_planner_node") { 
    
    initialize_map();
    
    path_pub_ = this->create_publisher<nav_msgs::msg::Path>("/generated_path", 1);
    map_marker_pub_ = this->create_publisher<visualization_msgs::msg::Marker>("/map_marker", 1);
    boundary_pub_ = this->create_publisher<visualization_msgs::msg::Marker>("/map_boundary", 1);

    timer_ = this->create_wall_timer(
        500ms, 
        std::bind(&AStarPlanner::run_planner_and_publisher, this)
    );
}

//析构函数（结束嘞）
AStarPlanner::~AStarPlanner() {
    for (AStarNode* n : all_nodes_) {
        delete n;
    }
}

//初始化地图
void AStarPlanner::initialize_map() {
    //先全干成0
    map_.resize(map_rows_, std::vector<int>(map_cols_, 0));

    //再用流提取成矩阵
    for (int y = 0; y < map_rows_; ++y) {
        std::stringstream ss(map[y]);
        for (int x = 0; x < map_cols_; ++x) {
            int val;
            ss >> val;
            map_[y][x] = val;
        }
    }
}

//启发函数（对角距离）
double AStarPlanner::heuristic(int x1, int y1, int x2, int y2) {
    int dx = std::abs(x1 - x2);
    int dy = std::abs(y1 - y2);
    double D = 1.0;
    double D2 = std::sqrt(2); 
    
    return D * (std::max(dx, dy) - std::min(dx, dy)) + D2 * std::min(dx, dy);
}

//判断这格能不能走
bool AStarPlanner::is_valid(int x, int y) {
    if (x < 0 || x >= map_cols_ || y < 0 || y >= map_rows_) {
        return false;
    }
    // 是0就能走
    return map_[y][x] == 0;
}

//回溯函数
std::vector<AStarNode*> AStarPlanner::reconstruct_path(AStarNode* end_node) {
    std::vector<AStarNode*> path;
    AStarNode* current = end_node;
    while (current != nullptr) { 
        path.push_back(current);
        current = current->parent;
    }
    //反转一下，从起点到终点
    std::reverse(path.begin(), path.end());
    return path;
}

//最重要的a*实现
std::vector<AStarNode*> AStarPlanner::a_star_search() {
    //避免内存泄漏
    for (AStarNode* n : all_nodes_) delete n;
    all_nodes_.clear();

    //起点终点不能走
    if (!is_valid(start_x_, start_y_) || !is_valid(end_x_, end_y_)) {
        return{};
    }

    //open表
    std::priority_queue<AStarNode*, std::vector<AStarNode*>, ComparF> open_list;
    std::map<std::pair<int, int>, AStarNode*> node_lookup;

    //开始搜索
    AStarNode* start_node = new AStarNode(start_x_, start_y_, 0.0, heuristic(start_x_, start_y_, end_x_, end_y_));
    all_nodes_.push_back(start_node); 
    open_list.push(start_node);
    node_lookup[start_node->show_pair()] = start_node;

    while (!open_list.empty()) {
        AStarNode* current = open_list.top();
        open_list.pop();

        if (current->x == end_x_ && current->y == end_y_) {
            return reconstruct_path(current); 
        }

        for (const auto& move : movements) {
            int next_x = current->x + move.dx; 
            int next_y = current->y + move.dy; 
            auto next_pair = std::make_pair(next_x, next_y);

            if (!is_valid(next_x, next_y)) continue;
            
            double new_g = current->g + move.cost;

            if (node_lookup.count(next_pair)) {
                AStarNode* next_node = node_lookup[next_pair];
                if (new_g < next_node->g) {
                    next_node->g = new_g;
                    next_node->f = new_g + next_node->h;
                    next_node->parent = current;
                    open_list.push(next_node); 
                }
            } else {
                double h_val = heuristic(next_x, next_y, end_x_, end_y_);
                AStarNode* next_node = new AStarNode(next_x, next_y, new_g, h_val, current);
                all_nodes_.push_back(next_node); 
                open_list.push(next_node);
                node_lookup[next_pair] = next_node;
            }
        }
    }
    return {};
}

//开干！
void AStarPlanner::run_planner_and_publisher() {
    auto path = a_star_search();

    publish_map_boundary(); 
    publish_map_marker(path); 
    publish_path(path);         
}

//发布地图网格和路径
void AStarPlanner::publish_map_marker(const std::vector<AStarNode*>& path) {
    visualization_msgs::msg::Marker map_marker;
    map_marker.header.frame_id = "map";
    map_marker.header.stamp = this->now();
    map_marker.ns = "map_grid";
    map_marker.id = 0;
    map_marker.type = visualization_msgs::msg::Marker::CUBE_LIST; 
    map_marker.action = visualization_msgs::msg::Marker::ADD;
    map_marker.scale.x = 1.0;
    map_marker.scale.y = 1.0;
    map_marker.scale.z = 0.05; 
    
    // 查找路径
    std::map<std::pair<int, int>, bool> path_set;
    for(const auto* node : path){
        int rviz_y = map_rows_ - 1 - node->y; 
        path_set[{node->x, rviz_y}] = true; 
    }
    
    for (int y = 0; y < map_rows_; ++y) {
        for (int x = 0; x < map_cols_; ++x) {
            int rviz_y = map_rows_ - 1 - y; 
            
            geometry_msgs::msg::Point p;
            p.x = static_cast<double>(x) + 0.5; 
            p.y = static_cast<double>(rviz_y) + 0.5;
            p.z = 0.025; 
            
            map_marker.points.push_back(p);
            
            std_msgs::msg::ColorRGBA color;
            
            if (map_[y][x] == 1) {
                //黑色（障碍物）
                color.r = 0.1f;
                color.g = 0.1f;
                color.b = 0.1f;
                color.a = 1.0f; 
            } else if (path_set.count({x, rviz_y})) {
                //路径(不填充，只是点)
                color.r = 0.0f;
                color.g = 0.0f;
                color.b = 0.0f;
                color.a = 0.0f; 
            } else {
                color.r = 0.0f;
                color.g = 0.0f;
                color.b = 0.0f;
                color.a = 0.0f; 
            }
            map_marker.colors.push_back(color);
        }
    }
    visualization_msgs::msg::Marker grid_marker;
    grid_marker.header.frame_id = "map";
    grid_marker.header.stamp = this->now();
    grid_marker.ns = "map_grid";
    grid_marker.id = 1; 
    grid_marker.type = visualization_msgs::msg::Marker::LINE_LIST;
    grid_marker.action = visualization_msgs::msg::Marker::ADD;
    grid_marker.scale.x = 0.02;
    grid_marker.color.r = 0.5f;
    grid_marker.color.g = 0.5f;
    grid_marker.color.b = 0.5f;
    grid_marker.color.a = 1.0f;

    geometry_msgs::msg::Point p;
    
    // 绘制垂直线
    for (int x = 0; x <= map_cols_; ++x) {
        p.x = static_cast<double>(x); p.y = 0.0; p.z = 0.0;
        grid_marker.points.push_back(p);
        p.x = static_cast<double>(x); p.y = static_cast<double>(map_rows_); p.z = 0.0;
        grid_marker.points.push_back(p);
    }
    
    // 绘制水平线
    for (int y = 0; y <= map_rows_; y++){
        p.x = 0.0; p.y = static_cast<double>(y); p.z = 0.0;
        grid_marker.points.push_back(p);
        p.x = static_cast<double>(map_cols_); p.y = static_cast<double>(y); p.z = 0.0;
        grid_marker.points.push_back(p);
    }

    map_marker_pub_->publish(grid_marker); 
    map_marker_pub_->publish(map_marker);
}

//发布边界
void AStarPlanner::publish_map_boundary() {
    visualization_msgs::msg::Marker boundary_marker;
    boundary_marker.header.frame_id = "map";
    boundary_marker.header.stamp = this->now();
    boundary_marker.ns = "map_boundary";
    boundary_marker.id = 0;
    
    boundary_marker.type = visualization_msgs::msg::Marker::LINE_STRIP;
    boundary_marker.action = visualization_msgs::msg::Marker::ADD;
    boundary_marker.scale.x = 0.1; 

    boundary_marker.color.r = 1.0f;
    boundary_marker.color.g = 0.0f; 
    boundary_marker.color.b = 0.0f; 
    boundary_marker.color.a = 1.0f; 

    geometry_msgs::msg::Point p;
    
    p.x = 0.0;
    p.y = 0.0;
    p.z = 0.0;
    boundary_marker.points.push_back(p);

    p.x = static_cast<double>(map_cols_);
    p.y = 0.0;
    boundary_marker.points.push_back(p);

    p.x = static_cast<double>(map_cols_);
    p.y = static_cast<double>(map_rows_);
    boundary_marker.points.push_back(p);

    p.x = 0.0;
    p.y = static_cast<double>(map_rows_);
    boundary_marker.points.push_back(p);

    p.x = 0.0;
    p.y = 0.0;
    boundary_marker.points.push_back(p);

    boundary_pub_->publish(boundary_marker);
}

//发布路径
void AStarPlanner::publish_path(const std::vector<AStarNode*>& path) { 
    nav_msgs::msg::Path generated_path;
    generated_path.header.frame_id = "map";
    generated_path.header.stamp = this->now();
    
    if (path.empty()) {
        path_pub_->publish(generated_path); 
        return;
    }
    
    for (const auto* node : path) {
        geometry_msgs::msg::PoseStamped pose;
        pose.header.frame_id = "map";
        pose.header.stamp = this->now();
        
        int rviz_y = map_rows_ - 1 - node->y;

        pose.pose.position.x = static_cast<double>(node->x) + 0.5;
        pose.pose.position.y = static_cast<double>(rviz_y) + 0.5;
        pose.pose.position.z = 0.5; 
        pose.pose.orientation.w = 1.0; 
        
        generated_path.poses.push_back(pose);
    }
    
    path_pub_->publish(generated_path);
}
