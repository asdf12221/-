# 02 · 感知任务

## 内容

工作空间包含两个 ROS 2 包：

- `perception_simulator_cpp`：感知仿真节点
- `safety_ert_pkg`：安全检测/告警节点

## 构建

```bash
cd ros2_ws
source /opt/ros/humble/setup.bash
colcon build --symlink-install
source install/setup.bash
```

各节点的 launch 文件和源代码分别位于对应包目录。原始 `answer.txt` 保存在
`submission/`。
