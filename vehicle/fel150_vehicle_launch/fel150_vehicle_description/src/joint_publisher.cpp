#include <cmath>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "rclcpp/rclcpp.hpp"
#include "autoware_vehicle_msgs/msg/steering_report.hpp"
#include "sensor_msgs/msg/joint_state.hpp"

using autoware_vehicle_msgs::msg::SteeringReport;
using sensor_msgs::msg::JointState;

// Publishes the FEL150 joint states, with the articulation joint taken from the steering report.
// Replaces joint_state_publisher: do not run both on /joint_states.
class JointPublisher : public rclcpp::Node
{
public:
  JointPublisher() : Node("joint_publisher")
  {
    const auto articulation_joint =
      this->declare_parameter<std::string>("articulation_joint", "articulation_joint");
    // Joints without a measurement, held at zero so that their links still get a TF.
    const auto fixed_joints = this->declare_parameter<std::vector<std::string>>(
      "fixed_joints",
      { "boom_joint", "rocker_joint", "tilt_link_joint", "t_link_joint", "bucket_hinge_joint",
        "tp_forward_link_joint", "front_wheel_left_joint", "front_wheel_right_joint",
        "rear_wheel_left_joint", "rear_wheel_right_joint" });

    // The articulation joint is always element 0.
    joint_state_.name.push_back(articulation_joint);
    joint_state_.name.insert(joint_state_.name.end(), fixed_joints.begin(), fixed_joints.end());
    joint_state_.position.assign(joint_state_.name.size(), 0.0);

    joint_state_pub_ = this->create_publisher<JointState>("/joint_states", 10);
    steering_sub_ = this->create_subscription<SteeringReport>("/vehicle/status/steering_status", 10,
      std::bind(&JointPublisher::steering_callback, this, std::placeholders::_1));
    RCLCPP_INFO(this->get_logger(), "Joint Publisher Node");

    joint_state_.header.stamp = now();
    joint_state_.position[0] = 0.0;
    publish_joint_state(joint_state_);
  }

private:
  void publish_joint_state(const JointState joint_states)
  {
    joint_state_pub_->publish(joint_states);
  }

  void steering_callback(const SteeringReport::SharedPtr msg)
  {
    // The FEL150 reports its hitch angle as the steering angle: same unit (rad) and sign (left
    // positive) as the URDF joint, so no conversion is needed.
    const double articulation = msg->steering_tire_angle;
    if (!std::isfinite(articulation)) {
      RCLCPP_WARN_THROTTLE(this->get_logger(), *this->get_clock(), 1000,
        "Ignoring non-finite steering angle");
      return;
    }
    joint_state_.header.stamp = msg->stamp;
    joint_state_.position[0] = articulation;
    publish_joint_state(joint_state_);
  }

  rclcpp::Subscription<SteeringReport>::SharedPtr steering_sub_;
  rclcpp::Publisher<JointState>::SharedPtr joint_state_pub_;

  JointState joint_state_;
};

int main(int argc, char** argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<JointPublisher>();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
