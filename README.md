<div align="center">

# HRT ROS 2 Assignments

### Robotics practice · ROS 2 · Planning · Perception · Mapping · Control

整理后的 ROS 2 课程作业仓库。每个任务都按独立作业单元展开，保留源代码、
配置、启动文件和必要的演示材料，移除 ROS 2 编译缓存与重复压缩包。

<p>
  <img src="https://img.shields.io/badge/ROS%202-Humble%20%7C%20兼容-22314E" alt="ROS 2">
  <img src="https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white" alt="C++ 17">
  <img src="https://img.shields.io/badge/structure-assignment--ready-4c8bf5" alt="Assignment-ready structure">
</p>

</div>

## 作业目录

| 编号 | 任务 | 主要内容 | 入口 |
| --- | --- | --- | --- |
| 01 | 规划入门 | 地图生成与 A* 路径规划 | [`01-planning`](assignments/01-planning) |
| 02 | 感知 | 仿真感知节点与安全检测 | [`02-perception`](assignments/02-perception) |
| 03 | 建图 / 坐标变换 | IMU、LiDAR 数据与 TF 变换 | [`03-mapping`](assignments/03-mapping) |
| 04 | 控制 | 速度控制与仿真状态节点 | [`04-control`](assignments/04-control) |
| 05 | ROS 2 基础 | 发布/订阅、launch 与 RViz2 | [`05-ros2-basics`](assignments/05-ros2-basics) |

每个任务采用统一结构：

```text
assignments/<task>/
├── README.md       # 任务说明、构建和运行方式
├── ros2_ws/        # 可直接 colcon build 的工作空间/源码
└── submission/     # 作业答案、截图和演示素材
```

## 通用环境

- Ubuntu 22.04
- ROS 2 Humble（其他 ROS 2 发行版可能需要调整依赖）
- `colcon`、`rviz2`、相关 ROS 2 消息和仿真工具包

通用构建流程：

```bash
cd assignments/<task>/ros2_ws
source /opt/ros/humble/setup.bash
rosdep install --from-paths src --ignore-src -r -y
colcon build --symlink-install
source install/setup.bash
```

生成的 `build/`、`install/`、`log/` 不提交到仓库；重新构建即可生成。

## 任务索引

### 01 · 规划入门

地图生成与 A* 规划节点，核心包为 `map_generate_and_astar_node`。构建后：

```bash
cd assignments/01-planning/ros2_ws
colcon build --symlink-install
source install/setup.bash
ros2 run map_generate_and_astar_node map_generate_and_astar_node
rviz2
```

### 02 · 感知

包含 `perception_simulator_cpp` 与 `safety_ert_pkg` 两个 ROS 2 包，分别用于
仿真感知和安全检测节点。具体 topic、launch 和节点说明见任务目录 README。

### 03 · 建图 / 坐标变换

包含 IMU / LiDAR rosbag、消息包、RViz 插件和 `template` 坐标变换节点。bag
文件属于本地演示素材，若 GitHub 体积限制不允许上传，可只保留 `metadata.yaml`
并在任务 README 中填写下载位置。

### 04 · 控制

核心包为 `my_fifth_work`，包含当前状态模拟器、速度控制器、配置文件和演示
视频/截图。控制节点源代码位于 `ros2_ws/src/my_fifth_work/`。

### 05 · ROS 2 基础

核心包为 `this_is_my_work`，包含 publisher、subscriber、launch 文件和 RViz2
配置，适合从工作空间级别演示 ROS 2 节点通信。

## 说明

本仓库是课程作业整理版，不声称所有任务都经过全新环境复现。原始作业中的
答案文本、截图和视频保存在各任务的 `submission/` 中；源码和可构建 ROS 2
包统一放在 `ros2_ws/` 中，便于检查和二次运行。
