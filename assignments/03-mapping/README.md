# 03 · 建图与坐标变换

## 内容

本任务包含 IMU / LiDAR 数据、消息定义、RViz 插件和坐标变换节点：

- `jsk_footstep_msgs`
- `jsk_recognition_msgs`
- `jsk_rviz_plugins_w`
- `template`（坐标变换节点）

## 构建与演示

```bash
cd ros2_ws
source /opt/ros/humble/setup.bash
colcon build --symlink-install
source install/setup.bash
```

根据 `ros2_ws/bag/` 中的 rosbag 播放 IMU 与 LiDAR 数据，再启动坐标变换
节点和 `rviz2` 查看结果。原始思路、截图和说明保存在 `submission/`。
