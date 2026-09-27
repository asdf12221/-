# 05 · ROS 2 基础任务

## 内容

核心包为 `this_is_my_work`，包含 publisher、subscriber、launch 文件和
RViz2 配置，用于演示 ROS 2 节点通信和可视化。

## 构建与运行

```bash
cd ros2_ws
source /opt/ros/humble/setup.bash
colcon build --symlink-install
source install/setup.bash
ros2 launch this_is_my_work launch.launch.py
```

如需分别运行节点，可使用 `ros2 run this_is_my_work ...` 查看包内可执行节点。
演示视频位于 `submission/`。
