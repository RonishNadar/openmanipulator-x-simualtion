#include <rclcpp/rclcpp.hpp>
#include <moveit/move_group_interface/move_group_interface.h>
#include <geometry_msgs/msg/pose.hpp>
#include <thread>

class ArmController : public rclcpp::Node
{
public:
    ArmController() : Node("arm_control_node",
        rclcpp::NodeOptions().automatically_declare_parameters_from_overrides(true))
    {}

    void run()
    {
        // ✅ Group and link names confirmed from your SRDF
        moveit::planning_interface::MoveGroupInterface arm(shared_from_this(), "arm");
        moveit::planning_interface::MoveGroupInterface gripper(shared_from_this(), "gripper");

        arm.setMaxVelocityScalingFactor(0.3);
        arm.setMaxAccelerationScalingFactor(0.3);
        arm.setPlanningTime(5.0);
        arm.setEndEffectorLink("end_effector_link");  // ✅ confirmed from SRDF

        RCLCPP_INFO(get_logger(), "Planning frame: %s", arm.getPlanningFrame().c_str());
        RCLCPP_INFO(get_logger(), "End effector link: %s", arm.getEndEffectorLink().c_str());

        // --- 1. Move to init pose ---
        RCLCPP_INFO(get_logger(), "Moving to init...");
        arm.setNamedTarget("init");
        arm.move();
        sleep(1);

        // --- 2. Move to home pose ---
        RCLCPP_INFO(get_logger(), "Moving to home...");
        arm.setNamedTarget("home");
        arm.move();
        sleep(1);

        // --- 3. Move to Cartesian pose via IK ---
        RCLCPP_INFO(get_logger(), "Moving to Cartesian target...");
        geometry_msgs::msg::Pose target_pose;
        target_pose.position.x = 0.25;
        target_pose.position.y = 0.0;
        target_pose.position.z = 0.25;
        target_pose.orientation.x = 0.0;
        target_pose.orientation.y = 0.0;
        target_pose.orientation.z = 0.0;
        target_pose.orientation.w = 1.0;

        arm.setPoseTarget(target_pose);

        moveit::planning_interface::MoveGroupInterface::Plan plan;
        if (arm.plan(plan) == moveit::core::MoveItErrorCode::SUCCESS) {
            RCLCPP_INFO(get_logger(), "Plan found! Executing...");
            arm.execute(plan);
        } else {
            RCLCPP_ERROR(get_logger(), "Planning failed! Try a different target pose.");
        }
        sleep(1);

        // --- 4. Open gripper ---
        RCLCPP_INFO(get_logger(), "Opening gripper...");
        gripper.setNamedTarget("open");
        gripper.move();
        sleep(1);

        // --- 5. Close gripper ---
        RCLCPP_INFO(get_logger(), "Closing gripper...");
        gripper.setNamedTarget("close");
        gripper.move();
        sleep(1);

        // --- 6. Move joints directly (radians) ---
        // joint1, joint2, joint3, joint4 (end_effector_joint is fixed/passive)
        RCLCPP_INFO(get_logger(), "Moving to joint target...");
        std::vector<double> joint_angles = {0.5, -0.8, 0.5, 0.5};
        arm.setJointValueTarget(joint_angles);
        arm.move();

        RCLCPP_INFO(get_logger(), "Done!");
    }
};

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<ArmController>();

    rclcpp::executors::SingleThreadedExecutor executor;
    executor.add_node(node);
    std::thread spinner([&executor]() { executor.spin(); });

    node->run();

    rclcpp::shutdown();
    spinner.join();
    return 0;
}