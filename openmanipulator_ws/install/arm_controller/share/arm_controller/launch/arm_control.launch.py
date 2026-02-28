from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import DeclareLaunchArgument
from ament_index_python.packages import get_package_share_directory
import os

def generate_launch_description():

    moveit_config_pkg = get_package_share_directory('open_manipulator_x_moveit_config')

    # Load robot description files
    urdf_file = os.path.join(moveit_config_pkg, 'config', 'open_manipulator_x.urdf.xacro')
    srdf_file = os.path.join(moveit_config_pkg, 'config', 'open_manipulator_x.srdf')
    kinematics_file = os.path.join(moveit_config_pkg, 'config', 'kinematics.yaml')

    # Process xacro to get URDF string
    import xacro
    robot_description_content = xacro.process_file(urdf_file).toxml()

    with open(srdf_file, 'r') as f:
        robot_description_semantic_content = f.read()

    import yaml
    with open(kinematics_file, 'r') as f:
        kinematics_yaml = yaml.safe_load(f)

    return LaunchDescription([
        Node(
            package='arm_controller',
            executable='arm_control',
            name='arm_control_node',
            output='screen',
            parameters=[
                {'robot_description': robot_description_content},
                {'robot_description_semantic': robot_description_semantic_content},
                {'robot_description_kinematics': kinematics_yaml},
            ]
        )
    ])

