#include <memory>
#include <algorithm>
#include <rclcpp/rclcpp.hpp>

// Pesan Sensor
#include "msgs/msg/cmps.hpp"
#include "msgs/msg/wallpid.hpp"
#include "msgs/msg/tof.hpp"

// Pesan Aktuator
#include "msgs/msg/jalan.hpp"
#include "msgs/msg/lengan.hpp"

// Header PID
#include "pid.hpp"

using std::placeholders::_1;
using namespace std::chrono_literals;

class WallPidTestNode : public rclcpp::Node {
public:
    WallPidTestNode() : Node("wall_pid_test_node"), 
                        wall_pid_(15, 0.1, 0.5, 1.2) 
    {
        // 1. Subscribers Sensor
        sub_cmps_ = this->create_subscription<msgs::msg::Cmps>(
            "/hexapod/cmps", 10, std::bind(&WallPidTestNode::cmpsCallback, this, _1));

        sub_wall_ = this->create_subscription<msgs::msg::Wallpid>(
            "/hexapod/wall", 10, std::bind(&WallPidTestNode::wallCallback, this, _1));

        sub_tof_ = this->create_subscription<msgs::msg::Tof>(
            "/hexapod/tof", 10, std::bind(&WallPidTestNode::tofCallback, this, _1));

        // 2. Publishers Aktuator
        pub_jalan_ = this->create_publisher<msgs::msg::Jalan>("/hexapod/jalan", 10);
        pub_lengan_ = this->create_publisher<msgs::msg::Lengan>("/hexapod/lengan", 10);

        // 3. Timer Loop Utama (10Hz / 100ms)
        fsm_timer_ = this->create_wall_timer(100ms, std::bind(&WallPidTestNode::fsmLoop, this));

        // Parameter kecepatan (Bisa diubah saat node jalan)
        this->declare_parameter("linear_speed", 0.0); // Set 0.0 dulu agar robot geser-geser di tempat untuk tes PID

        last_time_ = this->now();

        RCLCPP_INFO(this->get_logger(), "🛠️ TEST MODE: Wall PID (right) Timer-Based Started 🛠️");
    }

private:
    WallPID wall_pid_;
    rclcpp::Time last_time_;

    // Variabel Penampung Sensor
    msgs::msg::Cmps current_cmps_;
    msgs::msg::Wallpid current_wall_;
    msgs::msg::Tof current_tof_;

    // ==========================================
    // CALLBACK SENSOR (Hanya menyimpan data terbaru)
    // ==========================================
    void cmpsCallback(const msgs::msg::Cmps::SharedPtr msg) { current_cmps_ = *msg; }
    void wallCallback(const msgs::msg::Wallpid::SharedPtr msg) { current_wall_ = *msg; }
    void tofCallback(const msgs::msg::Tof::SharedPtr msg) { current_tof_ = *msg; }
// ==========================================
    // LOOP UTAMA (Dieksekusi konstan 10x per detik)
    // ==========================================
    void fsmLoop() {
        auto jalan_msg = msgs::msg::Jalan();
        auto lengan_msg = msgs::msg::Lengan();

        // Amankan lengan di posisi 0 (depan)
        lengan_msg.mode = 0;
        lengan_msg.sudutputar = 0;

        // Hitung dt (Delta Time) murni berdasarkan putaran loop
        auto current_time = this->now();
        double dt = (current_time - last_time_).seconds();
        last_time_ = current_time;
        float offset = 5.8;

        // Cegah dt aneh di putaran pertama
        if (dt <= 0.0 || dt > 1.0) dt = 0.1; 

        // ==========================================
        // PERSIAPAN DATA SENSOR
        // ==========================================
        // Masukkan ke variabel agar kode lebih rapi dan aman dari salah ketik
        double L0 = current_wall_.right[0] - offset;
        double L1 = current_wall_.right[1];
        double L2 = current_wall_.right[2] - offset;

        if (L0 < 0.0) L0 = 0.0;
        if (L2 < 0.0) L2 = 0.0;
        
        // Kalkulasi rata-rata dengan tanda kurung yang benar
        double rata_rata_sensor = (L0 + L1 + L2) / 3.0;

        // ==========================================
        // KALKULASI WALL PID (SENSOR KIRI)
        // ==========================================
        double koreksi_strafing = wall_pid_.compute(L0, L1, L2, dt);

        // Limit hasil PID (Clamp) agar tidak terlalu liar
        koreksi_strafing = std::clamp(koreksi_strafing, -10.0, 10.0);

        // ==========================================
        // PERINTAH GERAK
        // ==========================================
        jalan_msg.mode = 0;   // Mode jalan
        jalan_msg.linear = -3; // Kecepatan maju default
        
        // Asumsi standar: lateral = geser samping (strafing), angular = rotasi.
        // Jika robot ternyata malah berputar, berarti firmware di bawahnya yang terbalik.
        jalan_msg.angular = koreksi_strafing ; 
        jalan_msg.lateral = 0.0; 

        // Print Monitor
        RCLCPP_INFO(this->get_logger(), 
            "PID Dinding Kiri | Sensor: [%.1f, %.1f, %.1f] | Output Strafing: %.2f | Rata-rata sensor : %.2f", 
            L0, L1, L2, jalan_msg.angular, rata_rata_sensor);

        // Publish
        pub_jalan_->publish(jalan_msg);
        pub_lengan_->publish(lengan_msg);
    }

    rclcpp::Subscription<msgs::msg::Cmps>::SharedPtr sub_cmps_;
    rclcpp::Subscription<msgs::msg::Wallpid>::SharedPtr sub_wall_;
    rclcpp::Subscription<msgs::msg::Tof>::SharedPtr sub_tof_;
    
    rclcpp::Publisher<msgs::msg::Jalan>::SharedPtr pub_jalan_;
    rclcpp::Publisher<msgs::msg::Lengan>::SharedPtr pub_lengan_;
    
    rclcpp::TimerBase::SharedPtr fsm_timer_;
};

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<WallPidTestNode>());
    rclcpp::shutdown();
    return 0;
}