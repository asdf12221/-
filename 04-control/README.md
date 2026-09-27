# 04 · 控制任务

## 内容

核心 ROS 2 包为 `my_fifth_work`，包含：

- 当前状态模拟器
- 速度控制器
- 控制参数配置
- C++ 节点入口

## 构建

```bash
cd ros2_ws
source /opt/ros/humble/setup.bash
colcon build --symlink-install
source install/setup.bash
```

控制任务的原始答案、测试代码和演示素材位于 `submission/`。
