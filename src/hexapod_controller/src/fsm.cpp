#include <rclcpp/rclcpp.hpp>

#include "msgs/msg/tof.hpp"
#include "msgs/msg/cmps.hpp"
#include "msgs/msg/wallpid.hpp"
#include "msgs/msg/jalan.hpp"

// Sertakan header Wall PID
#include "pid.hpp" 

using std::placeholders::_1;

class FSMNode : public rclcpp::Node
{
public:
    FSMNode() : Node("fsm_node"), 
                // Inisialisasi Kp, Ki, Kd, dan Setpoint (3.0 cm)
                wall_pid_(10, 1.4, 1.55, 50) 
    {
        sub_cmps_ = create_subscription<msgs::msg::Cmps>(
            "/hexapod/cmps", 10, std::bind(&FSMNode::cmpsCallback, this, _1));

        sub_wall_ = create_subscription<msgs::msg::Wallpid>(
            "/hexapod/wall", 10, std::bind(&FSMNode::wallCallback, this, _1));

        // Kita tetap subscribe TOF karena callback ini dipakai sebagai trigger loop
        sub_tof_ = create_subscription<msgs::msg::Tof>(
            "/hexapod/tof", 10, std::bind(&FSMNode::tofCallback, this, _1));

        pub_jalan_ = create_publisher<msgs::msg::Jalan>("/hexapod/jalan", 10);

        last_time_ = this->now();

        RCLCPP_INFO(get_logger(), "FSM Node Started - TEST MODE WALL PID (RIGHT) ACTIVE");
    }

private:
    rclcpp::Subscription<msgs::msg::Cmps>::SharedPtr sub_cmps_;
    rclcpp::Subscription<msgs::msg::Wallpid>::SharedPtr sub_wall_;
    rclcpp::Subscription<msgs::msg::Tof>::SharedPtr sub_tof_;
    rclcpp::Publisher<msgs::msg::Jalan>::SharedPtr pub_jalan_;

    msgs::msg::Cmps current_cmps_;
    msgs::msg::Wallpid current_wall_;
    
    WallPID wall_pid_;
    rclcpp::Time last_time_;

    void cmpsCallback(const msgs::msg::Cmps::SharedPtr msg) {
        current_cmps_ = *msg;
    }

    void wallCallback(const msgs::msg::Wallpid::SharedPtr msg) {
        current_wall_ = *msg;
    }

    // Callback TOF digunakan sebagai pemicu timer dt dan eksekusi PID
    void tofCallback(const msgs::msg::Tof::SharedPtr msg)
    {
        // Supress warning unreferenced variable karena msg TOF tidak kita pakai sementara
        (void)msg; 

        msgs::msg::Jalan jalan;
        
        // Hitung Delta Time (dt) dalam satuan detik
        auto current_time = this->now();
        double dt = (current_time - last_time_).seconds();
        last_time_ = current_time;

        // ==========================================
        // FSM LOGIC - MODE TESTING PID (ISOLASI SUMBU Y - KANAN)
        // ==========================================
        jalan.mode = 1;      // Mode jalan aktif
        jalan.linear = 0.0;  // Tahan agar tidak maju/mundur

        // Hitung koreksi PID menggunakan 3 sensor KANAN
        double koreksi_strafing = wall_pid_.compute(
            current_wall_.right[0],
            current_wall_.right[1],
            current_wall_.right[2],
            dt
        );

        if (koreksi_strafing > 10.0) koreksi_strafing = 10.0;
        if (koreksi_strafing < -10.0) koreksi_strafing = -10.0;

        // Terapkan ke sumbu Y (Dibalik / Di-invers untuk arah Kanan)
        jalan.angular = koreksi_strafing; 
        
        // Tahan agar tidak berputar
        jalan.lateral = 0.0; 

        // Print nilai array RIGHT, bukan LEFT
        RCLCPP_INFO(get_logger(), "TEST PID | R1:%.1f R2:%.1f R3:%.1f | Output Y: %.2f", 
                    current_wall_.right[0], current_wall_.right[1], current_wall_.right[2], 
                    jalan.angular);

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