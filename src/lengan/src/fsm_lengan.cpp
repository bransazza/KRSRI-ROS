#include <memory>
#include <rclcpp/rclcpp.hpp>
#include "msgs/msg/detection.hpp"
#include "msgs/msg/lengan.hpp"

using std::placeholders::_1;
using namespace std::chrono_literals;

class FsmLenganNode : public rclcpp::Node {
public:
    FsmLenganNode() : Node("fsm_lengan_node") {
        sub_vision_ = this->create_subscription<msgs::msg::Detection>(
            "/detection_data", 10, std::bind(&FsmLenganNode::visionCallback, this, _1));

        pub_lengan_ = this->create_publisher<msgs::msg::Lengan>("/hexapod/lengan", 10);
        timer_ = this->create_wall_timer(500ms, std::bind(&FsmLenganNode::checkTimeout, this));

        // Parameter efisiensi
        this->declare_parameter("kp", 0.12);            // Diperhalus dikit biar gak agresif
        this->declare_parameter("center_frame", 320);
        this->declare_parameter("tolerance", 70);       // Offset toleransi (±40px dari tengah)
        this->declare_parameter("deadzone", 5);         // Error kecil di bawah 5px diabaikan (mencegah jitter)
        
        RCLCPP_INFO(this->get_logger(), "FSM Lengan KRSRI 2026 - Optimized Mode Started 🔥");
    }

private:
    void visionCallback(const msgs::msg::Detection::SharedPtr msg) {
        last_detection_time_ = this->now();
        
        double kp = this->get_parameter("kp").as_double();
        int center_frame = this->get_parameter("center_frame").as_int();
        int tolerance = this->get_parameter("tolerance").as_int();
        int deadzone = this->get_parameter("deadzone").as_int();

        int error = center_frame - msg->cx;

        // 1. Logika Deadzone (Efisiensi Servo)
        // Jika error sangat kecil, jangan gerakkan servo agar awet dan tidak bergetar
        if (std::abs(error) > deadzone) {
            output_sudut_ += static_cast<int>(error * kp);
        }

        // Limit sudut servo
        if (output_sudut_ > 180) output_sudut_ = 180;
        if (output_sudut_ < 0) output_sudut_ = 0;

        // 2. Tentukan Mode dengan Offset (Tolerance)
        auto command = msgs::msg::Lengan();
        
        // Cek apakah label korban DAN berada dalam rentang toleransi offset
        // Misal tolerance 40, berarti dari 280px sampai 360px dianggap "Pas"
        bool is_centered_enough = std::abs(error) <= tolerance;

        if (msg->label == "motor" && is_centered_enough) {
            command.mode = 1; // Langsung ambil tanpa nunggu tepat di 320
        } else {
            command.mode = 0; // Tetap tracking atau standby
        }

        command.sudutputar = output_sudut_;
        pub_lengan_->publish(command);
    }

    void checkTimeout() {
        auto now = this->now();
        if ((now - last_detection_time_) > 1s) {
            auto command = msgs::msg::Lengan();
            command.mode = 0;
            // output_sudut_ = 90; // Opsional: tetap di posisi terakhir atau balik tengah
            command.sudutputar = output_sudut_;
            pub_lengan_->publish(command);
        }
    }

    rclcpp::Subscription<msgs::msg::Detection>::SharedPtr sub_vision_;
    rclcpp::Publisher<msgs::msg::Lengan>::SharedPtr pub_lengan_;
    rclcpp::TimerBase::SharedPtr timer_;
    
    int output_sudut_ = 90;
    rclcpp::Time last_detection_time_{0, 0, RCL_ROS_TIME};
};

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<FsmLenganNode>());
    rclcpp::shutdown();
    return 0;
}