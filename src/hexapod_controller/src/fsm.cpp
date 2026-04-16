#include <rclcpp/rclcpp.hpp>

#include "msgs/msg/tof.hpp"
#include "msgs/msg/jalan.hpp"

using std::placeholders::_1;

class FSMNode : public rclcpp::Node
{
public:
    FSMNode() : Node("fsm_node")
    {
        sub_tof_ = create_subscription<msgs::msg::Tof>(
            "/hexapod/tof",
            10,
            std::bind(&FSMNode::tofCallback, this, _1));

        pub_jalan_ = create_publisher<msgs::msg::Jalan>(
            "/hexapod/jalan",
            10);

        RCLCPP_INFO(get_logger(), "FSM Node Started");
    }

private:
    rclcpp::Subscription<msgs::msg::Tof>::SharedPtr sub_tof_;
    rclcpp::Publisher<msgs::msg::Jalan>::SharedPtr pub_jalan_;

    void tofCallback(const msgs::msg::Tof::SharedPtr msg)
    {
        msgs::msg::Jalan jalan;

        float jarak = msg->back;

        // ===============================
        // FSM LOGIC
        // ===============================
        if (jarak < 50.0)
        {
            // STOP
            jalan.mode = 0;
            jalan.linear = 0.0;
            jalan.angular = 0.0;
            jalan.lateral = 0.0;

            RCLCPP_INFO(get_logger(), "STOP - Obstacle detected");
        }
        else
        {
            // MAJU
            jalan.mode = 1;
            jalan.linear = 0.2;
            jalan.angular = 0.0;
            jalan.lateral = 0.0;

            RCLCPP_INFO(get_logger(), "MAJU - Aman");
        }

        pub_jalan_->publish(jalan);
    }
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<FSMNode>());
    rclcpp::shutdown();
    return 0;
}