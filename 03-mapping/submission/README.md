检查操作：

cd ~/my\_third\_work

colcon build

然后打开四个终端窗口

1\.

source install/setup.bash

ros2 bag play -l bag/imu\_bag/r.......(tap）

2\.

source

ros2 bag play -l bag/lidar\_bag/r......(tap)

3\.

source

ros2 run temple transform\_node

4\.

source

rviz2

然后添加三个桩桶

