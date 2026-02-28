## Terminal1 — Gazebo

```bash
source ~/ROSProjects/openmanipulator_ws/install/setup.bash
ros2 launch open_manipulator_x_bringup gazebo.launch.py
```

## Terminal2 — MoveIt2 move_group

```bash
source ~/ROSProjects/openmanipulator_ws/install/setup.bash
ros2 launch open_manipulator_x_moveit_config moveit_gazebo.launch.py
```

## Terminal3 — Your controller node

```bash
source ~/ROSProjects/openmanipulator_ws/install/setup.bash
ros2 launch arm_controller arm_control.launch.py
```
