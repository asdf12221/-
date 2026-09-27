# 01 · 规划入门

## 内容

地图生成与 A* 路径规划 ROS 2 节点，包名为 `map_generate_and_astar_node`。

## 构建与运行

```bash
cd ros2_ws
source /opt/ros/humble/setup.bash
colcon build --symlink-install
source install/setup.bash
ros2 run map_generate_and_astar_node map_generate_and_astar_node
```

另开终端运行 `rviz2` 进行可视化验收。原始说明和结果图位于 `submission/`。
