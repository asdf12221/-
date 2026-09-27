首先
colcon build



然后
source install/setup.bash



运行ai节点
ros2 launch perception\_simulator\_cpp simulation.launch.py



运行safety\_alart\_node节点
ros2 run safety\_alert\_pkg safety\_alert\_node



验证输出
ros2 topic echo /system/stop\_alert

