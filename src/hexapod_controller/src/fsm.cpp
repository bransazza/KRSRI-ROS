#include <rclcpp/rclcpp.hpp>

#include "msgs/msg/tof.hpp"
#include "msgs/msg/cmps.hpp"
#include "msgs/msg/wallpid.hpp"
#include "msgs/msg/jalan.hpp"
#include "msgs/msg/lengan.hpp" 

// Sertakan header Wall PID
#include "pid.hpp" 

using std::placeholders::_1;

class FSMNode : public rclcpp::Node
{
public:
    FSMNode() : Node("fsm_node"), 
                // Inisialisasi Kp, Ki, Kd, dan Setpoint (3.0 cm)
                wall_pid_(10, 1.4, 1.55, 16),
                state_(0) 
    {
        sub_cmps_ = create_subscription<msgs::msg::Cmps>(
            "/hexapod/cmps", 10, std::bind(&FSMNode::cmpsCallback, this, _1));

        sub_wall_ = create_subscription<msgs::msg::Wallpid>(
            "/hexapod/wall", 10, std::bind(&FSMNode::wallCallback, this, _1));

        sub_tof_ = create_subscription<msgs::msg::Tof>(
            "/hexapod/tof", 10, std::bind(&FSMNode::tofCallback, this, _1));

        pub_jalan_ = create_publisher<msgs::msg::Jalan>("/hexapod/jalan", 10);
        
        // SETUP LENGAN: Inisialisasi publisher lengan
        pub_lengan_ = create_publisher<msgs::msg::Lengan>("/hexapod/lengan", 10);

        last_time_ = this->now();

        RCLCPP_INFO(get_logger(), "FSM Node Started - TEST MODE WALL PID ACTIVE");
    }

private:
    rclcpp::Subscription<msgs::msg::Cmps>::SharedPtr sub_cmps_;
    rclcpp::Subscription<msgs::msg::Wallpid>::SharedPtr sub_wall_;
    rclcpp::Subscription<msgs::msg::Tof>::SharedPtr sub_tof_;
    
    rclcpp::Publisher<msgs::msg::Jalan>::SharedPtr pub_jalan_;
    rclcpp::Publisher<msgs::msg::Lengan>::SharedPtr pub_lengan_; // Pointer publisher lengan

    msgs::msg::Cmps current_cmps_;
    msgs::msg::Wallpid current_wall_;
    msgs::msg::Tof current_tof_;
    
    WallPID wall_pid_;
    rclcpp::Time last_time_;

    int state_;

    void cmpsCallback(const msgs::msg::Cmps::SharedPtr msg) {
        current_cmps_ = *msg;
    }

    void wallCallback(const msgs::msg::Wallpid::SharedPtr msg) {
        current_wall_ = *msg;
    }

    void tofCallback(const msgs::msg::Tof::SharedPtr msg)
    {
        current_tof_ = *msg; 

        msgs::msg::Jalan jalan;
        msgs::msg::Lengan lengan; // SETUP LENGAN: Variabel penampung pesan lengan
        
        // Default Lengan (agar aman dan tidak bergerak sendiri)
        lengan.mode = 0; 
        lengan.sudutputar = 0;
        
        // Hitung Delta Time (dt) dalam satuan detik
        auto current_time = this->now();
        double dt = (current_time - last_time_).seconds();
        last_time_ = current_time;
        
        switch (state_) {
            case 0: {
                // CASE 0: Maju dari Start menuju area K-1
                jalan.mode = 0; 
                
                if (current_tof_.back < 50.0) {
                    jalan.linear = 10.0; 
                    
                    // Eksekusi wall_pid_kiri
                    /*double koreksi_strafing = wall_pid_.compute(
                        current_wall_.left[0], 
                        current_wall_.left[1], 
                        current_wall_.left[2], 
                        dt
                    );
                    if (koreksi_strafing > 10.0) koreksi_strafing = 10.0;
                    if (koreksi_strafing < -10.0) koreksi_strafing = -10.0;
                    jalan.angular = koreksi_strafing;
                    */
                    jalan.angular = 0.0;
                    jalan.lateral = 0.0;
                    RCLCPP_INFO(get_logger(), "CASE 0: Maju ke K-1 | Jarak Blkng: %.1f cm | PID L[%.1f, %.1f, %.1f] Out: %.2f", 
                                current_tof_.back, current_wall_.left[0], current_wall_.left[1], current_wall_.left[2], jalan.angular);
                } else {
                    jalan.linear = 0.0;
                    jalan.angular = 0.0;
                    jalan.lateral = 0.0;
                    
                    RCLCPP_INFO(get_logger(), "CASE 0 SELESAI: Target 50cm tercapai. Masuk mode Ambil Korban.");
                    
                    // SETUP LENGAN: Contoh eksekusi lengan saat sampai tujuan
                    // lengan.mode = 1; // Misal mode 1 untuk ambil korban
                    
                    state_ = 1; 
                }
                break;
            }

            case 1: {
                // CASE 1: Maju melewati R1 (Jalan Pecah)
                jalan.mode = 0; 
                
                if (current_tof_.back < 112.0) {
                    jalan.linear = 10.0; 
                    
                    // Eksekusi wall_pid_kiri
                    /*double koreksi_strafing = wall_pid_.compute(
                        current_wall_.left[0], 
                        current_wall_.left[1], 
                        current_wall_.left[2], 
                        dt
                    //);
                    //if (koreksi_strafing > 10.0) koreksi_strafing = 10.0;
                    //if (koreksi_strafing < -10.0) koreksi_strafing = -10.0;
                    /jalan.angular = koreksi_strafing;*/
                    jalan.angular = 0.0;
                    jalan.lateral = 0.0;

                    RCLCPP_INFO(get_logger(), "CASE 1: Melewati R1 | Jarak Blkng: %.1f cm | PID L[%.1f, %.1f, %.1f] Out: %.2f", 
                                current_tof_.back, current_wall_.left[0], current_wall_.left[1], current_wall_.left[2], jalan.angular);
                } else {
                    jalan.linear = 0.0;
                    jalan.angular = 0.0;
                    jalan.lateral = 0.0;
                    
                    RCLCPP_INFO(get_logger(), "CASE 1 SELESAI: Target 110cm tercapai. Siap lanjut Case 2.");
                    state_ = 2; 
                }
                break;
            }

            case 2: {
                // Maju lurus di R2-R3 (Bidang miring) hingga masuk R4
                double batas_kemiringan = 17.0; 
                
                if (std::abs(current_cmps_.pitch) > batas_kemiringan) {
                    jalan.mode = 2; 
                } else {
                    jalan.mode = 0; 
                }

                if (current_tof_.front > 16.0) {
                    jalan.linear = 10.0; 
    
                    // PERBAIKAN INDEKS: Kiri = 0, 1, 2
                    /*double koreksi_strafing = wall_pid_.compute(
                        current_wall_.left[0], 
                        current_wall_.left[1], 
                        current_wall_.left[2], 
                        dt
                    );
                    
                    if (koreksi_strafing > 10.0) koreksi_strafing = 10.0;
                    if (koreksi_strafing < -10.0) koreksi_strafing = -10.0;
                    
                    jalan.angular = koreksi_strafing;
                    */
                    jalan.angular = 0.0;
                    jalan.lateral = 0.0;

                    RCLCPP_INFO(get_logger(), "CASE 2: Maju ke R4 | Depan: %.1f cm | Mode: %d | Pitch: %.1f | PID L[%.1f, %.1f, %.1f] Out: %.2f", 
                                current_tof_.front, jalan.mode, current_cmps_.pitch, 
                                current_wall_.left[0], current_wall_.left[1], current_wall_.left[2], jalan.angular);
                } else {
                    jalan.linear = 0.0; 
                    jalan.angular = 0.0;
                    jalan.lateral = 0.0;
                    jalan.mode = 0; 
                    
                    RCLCPP_INFO(get_logger(), "CASE 2 SELESAI: Jarak depan 30cm tercapai. Masuk mode Letakkan Korban.");
                    // state_ = 3; 
                }
                break;
            }

            case 3: {
                // Maju sampai jarak depan tersisa 3 cm
                jalan.mode = 0; 
                
                if (current_tof_.front > 3.0) {
                    jalan.linear = 5.0; 
                    
                    // PERBAIKAN INDEKS: Kiri = 0, 1, 2
                    double koreksi_strafing = wall_pid_.compute(
                        current_wall_.left[0], 
                        current_wall_.left[1], 
                        current_wall_.left[2], 
                        dt
                    );
                    
                    if (koreksi_strafing > 10.0) koreksi_strafing = 10.0;
                    if (koreksi_strafing < -10.0) koreksi_strafing = -10.0;
                    
                    jalan.angular = koreksi_strafing;
                    jalan.lateral = 0.0;

                    RCLCPP_INFO(get_logger(), "CASE 3: Maju mendekat | Depan: %.1f cm | PID L[%.1f, %.1f, %.1f] Out: %.2f", 
                                current_tof_.front, current_wall_.left[0], current_wall_.left[1], current_wall_.left[2], jalan.angular);
                } else {
                    jalan.linear = 0.0;
                    jalan.angular = 0.0;
                    jalan.lateral = 0.0;
                    
                    RCLCPP_INFO(get_logger(), "CASE 3 SELESAI: Target 3 cm di depan tercapai. Robot berhenti.");
                    //  state_ = 4; 
                }
                break;
            }

            case 4: {
                // Crab walk ke kiri, pantau Lidar kanan
                jalan.mode = 3; 

                // PERBAIKAN INDEKS: Kanan (Tengah) = 4
                if (current_wall_.right[4] > 25.0) {
                    jalan.angular = -5.0; 
                    
                    double target_jarak_depan = 3.0; 
                    double error_depan = current_tof_.front - target_jarak_depan;
                    
                    double Kp_depan = 1.0; 
                    double koreksi_maju = Kp_depan * error_depan;
                    
                    if (koreksi_maju > 5.0) koreksi_maju = 5.0;
                    if (koreksi_maju < -5.0) koreksi_maju = -5.0;
                    
                    jalan.linear = koreksi_maju; 
                    jalan.lateral = 0.0; 

                    RCLCPP_INFO(get_logger(), "CASE 4: Crab Walk Kiri | Kanan: %.1f cm | Depan: %.1f cm | Ang(Kiri): %.2f | Lin(Koreksi): %.2f", 
                                current_wall_.right[4], current_tof_.front, jalan.angular, jalan.linear);
                } else {
                    jalan.linear = 0.0;
                    jalan.angular = 0.0;
                    jalan.lateral = 0.0;
                    jalan.mode = 0; 
                    
                    RCLCPP_INFO(get_logger(), "CASE 4 SELESAI: Jarak kanan target tercapai. Robot berhenti.");
                    state_ = 5; 
                }
                break;
            }

            case 5: {
                // Mundur sampai depan membaca 20 cm
                jalan.mode = 0; 
                
                if (current_tof_.front < 20.0) {
                    jalan.linear = -5.0; 
                    
                    // PERBAIKAN INDEKS: Kanan = 3, 4, 5
                    double koreksi_strafing = wall_pid_.compute(
                        current_wall_.right[3], 
                        current_wall_.right[4], 
                        current_wall_.right[5], 
                        dt
                    );
                    
                    if (koreksi_strafing > 10.0) koreksi_strafing = 10.0;
                    if (koreksi_strafing < -10.0) koreksi_strafing = -10.0;
                    
                    jalan.angular = koreksi_strafing;
                    jalan.lateral = 0.0; 

                    RCLCPP_INFO(get_logger(), "CASE 5: Mundur | Depan: %.1f cm | PID R[%.1f, %.1f, %.1f] Out: %.2f", 
                                current_tof_.front, current_wall_.right[3], current_wall_.right[4], current_wall_.right[5], jalan.angular);
                } else {
                    jalan.linear = 0.0;
                    jalan.angular = 0.0;
                    jalan.lateral = 0.0;
                    
                    RCLCPP_INFO(get_logger(), "CASE 5 SELESAI: Jarak depan 20 cm tercapai. Robot berhenti.");
                    state_ = 6; 
                }
                break;
            }

            case 6: {
                // Crab walk ke kiri sampai Lidar kanan mendeteksi jarak <= 3 cm
                jalan.mode = 3; 

                // PERBAIKAN INDEKS: Kanan (Tengah) = 4
                if (current_wall_.right[4] > 3.0) {
                    jalan.angular = -5.0; 
                    
                    double target_jarak_depan = 20.0; 
                    double error_depan = current_tof_.front - target_jarak_depan;
                    
                    double Kp_depan = 1.0; 
                    double koreksi_maju = Kp_depan * error_depan;
                    
                    if (koreksi_maju > 5.0) koreksi_maju = 5.0;
                    if (koreksi_maju < -5.0) koreksi_maju = -5.0;
                    
                    jalan.linear = koreksi_maju; 
                    jalan.lateral = 0.0; 

                    RCLCPP_INFO(get_logger(), "CASE 6: Crab Walk Kiri | Kanan: %.1f cm | Depan: %.1f cm | Ang(Kiri): %.2f | Lin(Koreksi): %.2f", 
                                current_wall_.right[4], current_tof_.front, jalan.angular, jalan.linear);
                } else {
                    jalan.linear = 0.0;
                    jalan.angular = 0.0;
                    jalan.lateral = 0.0;
                    jalan.mode = 0; 
                    
                    RCLCPP_INFO(get_logger(), "CASE 6 SELESAI: Jarak kanan 3 cm tercapai. Robot berhenti.");
                    state_ = 7; 
                }
                break;
            }

            case 7: {
                // Mundur sampai depan mendeteksi jarak 49 cm
                jalan.mode = 0; 
                
                if (current_tof_.front < 49.0) {
                    jalan.linear = -5.0; 
                    
                    // PERBAIKAN INDEKS: Kiri = 0, 1, 2
                    double koreksi_strafing = wall_pid_.compute(
                        current_wall_.left[0], 
                        current_wall_.left[1], 
                        current_wall_.left[2], 
                        dt
                    );
                    
                    if (koreksi_strafing > 10.0) koreksi_strafing = 10.0;
                    if (koreksi_strafing < -10.0) koreksi_strafing = -10.0;
                    
                    jalan.angular = koreksi_strafing;
                    jalan.lateral = 0.0;

                    RCLCPP_INFO(get_logger(), "CASE 7: Mundur | Depan: %.1f cm | PID L[%.1f, %.1f, %.1f] Out: %.2f", 
                                current_tof_.front, current_wall_.left[0], current_wall_.left[1], current_wall_.left[2], jalan.angular);
                } else {
                    jalan.linear = 0.0;
                    jalan.angular = 0.0;
                    jalan.lateral = 0.0;
                    
                    RCLCPP_INFO(get_logger(), "CASE 7 SELESAI: Jarak depan 49 cm tercapai. Robot berhenti.");
                    state_ = 8; 
                }
                break;
            }

            case 8: {
                // Crab walk ke kanan sampai Lidar kanan mendeteksi jarak <= 8 cm
                jalan.mode = 3; 

                // PERBAIKAN INDEKS: Kanan (Tengah) = 4
                if (current_wall_.right[4] > 8.0) {
                    jalan.angular = 5.0; 
                    
                    double target_jarak_depan = 49.0; 
                    double error_depan = current_tof_.front - target_jarak_depan;
                    
                    double Kp_depan = 1.0; 
                    double koreksi_maju = Kp_depan * error_depan;
                    
                    if (koreksi_maju > 5.0) koreksi_maju = 5.0;
                    if (koreksi_maju < -5.0) koreksi_maju = -5.0;
                    
                    jalan.linear = koreksi_maju; 
                    jalan.lateral = 0.0; 

                    RCLCPP_INFO(get_logger(), "CASE 8: Crab Walk Kanan | Kanan: %.1f cm | Depan: %.1f cm | Ang(Kanan): %.2f | Lin(Koreksi): %.2f", 
                                current_wall_.right[4], current_tof_.front, jalan.angular, jalan.linear);
                } else {
                    jalan.linear = 0.0;
                    jalan.angular = 0.0;
                    jalan.lateral = 0.0;
                    jalan.mode = 0; 
                    
                    RCLCPP_INFO(get_logger(), "CASE 8 SELESAI: Jarak kanan 8 cm tercapai. Robot berhenti.");
                    state_ = 9; 
                }
                break;
            }

            case 9: {
                // Mundur sampai depan mendeteksi jarak 105 cm
                jalan.mode = 0; 

                if (current_tof_.front < 105.0) {
                    jalan.linear = -5.0; 
                    
                    // PERBAIKAN INDEKS: Kanan = 3, 4, 5
                    double koreksi_strafing = wall_pid_.compute(
                        current_wall_.right[3], 
                        current_wall_.right[4], 
                        current_wall_.right[5], 
                        dt
                    );
                    
                    if (koreksi_strafing > 10.0) koreksi_strafing = 10.0;
                    if (koreksi_strafing < -10.0) koreksi_strafing = -10.0;
                    
                    jalan.angular = koreksi_strafing;
                    jalan.lateral = 0.0; 

                    RCLCPP_INFO(get_logger(), "CASE 9: Mundur | Depan: %.1f cm | PID R[%.1f, %.1f, %.1f] Out: %.2f", 
                                current_tof_.front, current_wall_.right[3], current_wall_.right[4], current_wall_.right[5], jalan.angular);
                } else {
                    jalan.linear = 0.0;
                    jalan.angular = 0.0;
                    jalan.lateral = 0.0;
                    
                    RCLCPP_INFO(get_logger(), "CASE 9 SELESAI: Jarak depan 105 cm tercapai. Robot berhenti.");
                    state_ = 10; 
                }
                break;
            }

            case 10: {
                // Mundur sampai depan mendeteksi jarak 187 cm
                jalan.mode = 0; 
                
                if (current_tof_.front < 187.0) {
                    jalan.linear = -5.0; 
                    
                    // PERBAIKAN INDEKS: Kanan = 3, 4, 5
                    double koreksi_strafing = wall_pid_.compute(
                        current_wall_.right[3], 
                        current_wall_.right[4], 
                        current_wall_.right[5], 
                        dt
                    );
                    
                    if (koreksi_strafing > 10.0) koreksi_strafing = 10.0;
                    if (koreksi_strafing < -10.0) koreksi_strafing = -10.0;
                    
                    jalan.angular = koreksi_strafing;
                    jalan.lateral = 0.0;

                    RCLCPP_INFO(get_logger(), "CASE 10: Mundur ke target K-2/SZ | Depan: %.1f cm | PID R Out: %.2f", 
                                current_tof_.front, jalan.angular);
                } else {
                    jalan.linear = 0.0;
                    jalan.angular = 0.0;
                    jalan.lateral = 0.0;
                    
                    RCLCPP_INFO(get_logger(), "CASE 10 SELESAI: Depan 187 cm. Masuk mode Letakkan Korban.");
                    state_ = 11; 
                }
                break;
            }

            case 11: {
                // Maju lagi sampai depan mendeteksi jarak 105 cm
                jalan.mode = 0; 
                
                if (current_tof_.front > 105.0) {
                    jalan.linear = 5.0; 
                    
                    // PERBAIKAN INDEKS: Kanan = 3, 4, 5
                    double koreksi_strafing = wall_pid_.compute(
                        current_wall_.right[3], 
                        current_wall_.right[4], 
                        current_wall_.right[5], 
                        dt
                    );
                    
                    if (koreksi_strafing > 10.0) koreksi_strafing = 10.0;
                    if (koreksi_strafing < -10.0) koreksi_strafing = -10.0;
                    
                    jalan.angular = koreksi_strafing;
                    jalan.lateral = 0.0;

                    RCLCPP_INFO(get_logger(), "CASE 11: Maju kembali | Depan: %.1f cm | PID R Out: %.2f", 
                                current_tof_.front, jalan.angular);
                } else {
                    jalan.linear = 0.0;
                    jalan.angular = 0.0;
                    jalan.lateral = 0.0;
                    
                    RCLCPP_INFO(get_logger(), "CASE 11 SELESAI: Depan 105 cm tercapai. Robot berhenti.");
                    state_ = 12; 
                }
                break;
            }

            case 12: {
                // Mundur sampai depan mendeteksi jarak 187 cm
                jalan.mode = 0; 
                
                if (current_tof_.front < 187.0) {
                    jalan.linear = -5.0; 
                    
                    // PERBAIKAN INDEKS: Kanan = 3, 4, 5
                    double koreksi_strafing = wall_pid_.compute(
                        current_wall_.right[3], 
                        current_wall_.right[4], 
                        current_wall_.right[5], 
                        dt
                    );
                    
                    if (koreksi_strafing > 10.0) koreksi_strafing = 10.0;
                    if (koreksi_strafing < -10.0) koreksi_strafing = -10.0;
                    
                    jalan.angular = koreksi_strafing;
                    jalan.lateral = 0.0;

                    RCLCPP_INFO(get_logger(), "CASE 12: Mundur ke target K-2/SZ | Depan: %.1f cm | PID R Out: %.2f", 
                                current_tof_.front, jalan.angular);
                } else {
                    jalan.linear = 0.0;
                    jalan.angular = 0.0;
                    jalan.lateral = 0.0;
                    
                    RCLCPP_INFO(get_logger(), "CASE 12 SELESAI: Depan 187 cm. Masuk mode Letakkan Korban.");
                    state_ = 13; 
                }
                break;
            }

            case 13: {
                // Crab walk ke kiri sampai Lidar kiri mendeteksi jarak <= 2 cm
                jalan.mode = 3; 

                // PERBAIKAN INDEKS: Kiri (Tengah) = 1
                if (current_wall_.left[1] > 2.0) {
                    jalan.angular = -5.0; 
                    
                    double target_jarak_belakang = 15.0; 
                    double error_belakang = target_jarak_belakang - current_tof_.back;
                    
                    double Kp_belakang = 1.0; 
                    double koreksi_maju = Kp_belakang * error_belakang;
                    
                    if (koreksi_maju > 5.0) koreksi_maju = 5.0;
                    if (koreksi_maju < -5.0) koreksi_maju = -5.0;
                    
                    jalan.linear = koreksi_maju; 
                    jalan.lateral = 0.0; 

                    RCLCPP_INFO(get_logger(), "CASE 13: Crab Walk Kiri | Kiri: %.1f cm | Blkng: %.1f cm | Ang(Kiri): %.2f | Lin(Koreksi): %.2f", 
                                current_wall_.left[1], current_tof_.back, jalan.angular, jalan.linear);
                } else {
                    jalan.linear = 0.0;
                    jalan.angular = 0.0;
                    jalan.lateral = 0.0;
                    jalan.mode = 0;  
                    
                    RCLCPP_INFO(get_logger(), "CASE 13 SELESAI: Jarak kiri 2 cm tercapai. Robot berhenti.");
                    state_ = 14; 
                }
                break;
            }

            case 14: {
                // Mundur menanjak hingga jarak belakang 20 cm
                double batas_kemiringan = 5.0; 
                
                if (std::abs(current_cmps_.pitch) > batas_kemiringan) {
                    jalan.mode = 1; 
                } else {
                    jalan.mode = 0; 
                }

                if (current_tof_.back > 30.0) {
                    jalan.linear = -5.0;
    
                    // PERBAIKAN INDEKS: Kiri = 0, 1, 2
                    double koreksi_strafing = wall_pid_.compute(
                        current_wall_.left[0], 
                        current_wall_.left[1], 
                        current_wall_.left[2], 
                        dt
                    );
                    
                    if (koreksi_strafing > 10.0) koreksi_strafing = 10.0;
                    if (koreksi_strafing < -10.0) koreksi_strafing = -10.0;
                    
                    jalan.angular = koreksi_strafing;
                    jalan.lateral = 0.0;

                    RCLCPP_INFO(get_logger(), "CASE 14: Mundur Nanjak | Blkng: %.1f cm | Mode: %d | Pitch: %.1f | PID L[%.1f, %.1f, %.1f] Out: %.2f", 
                                current_tof_.back, jalan.mode, current_cmps_.pitch, 
                                current_wall_.left[0], current_wall_.left[1], current_wall_.left[2], jalan.angular);
                } else {
                    jalan.linear = 0.0; 
                    jalan.angular = 0.0;
                    jalan.lateral = 0.0;
                    jalan.mode = 0; 
                    
                    RCLCPP_INFO(get_logger(), "CASE 14 SELESAI: Jarak belakang 20 cm tercapai. Robot berhenti.");
                    state_ = 15; 
                }
                break;
            }

            case 15: {
                // Crab walk ke kanan sampai Lidar kanan mendeteksi jarak <= 2 cm
                jalan.mode = 3; 

                // PERBAIKAN INDEKS: Kanan (Tengah) = 4
                if (current_wall_.right[4] > 2.0) {
                    jalan.angular = 5.0; 
                    
                    double target_jarak_depan = 10.0; 
                    double error_depan = current_tof_.front - target_jarak_depan;
                    
                    double Kp_depan = 1.0; 
                    double koreksi_maju = Kp_depan * error_depan;
                    
                    if (koreksi_maju > 5.0) koreksi_maju = 5.0;
                    if (koreksi_maju < -5.0) koreksi_maju = -5.0;
                    
                    jalan.linear = koreksi_maju; 
                    jalan.lateral = 0.0; 

                    RCLCPP_INFO(get_logger(), "CASE 15: Crab Walk Kanan | Kanan: %.1f cm | Depan: %.1f cm | Ang(Kanan): %.2f | Lin(Koreksi): %.2f", 
                                current_wall_.right[4], current_tof_.front, jalan.angular, jalan.linear);
                } else {
                    jalan.linear = 0.0;
                    jalan.angular = 0.0;
                    jalan.lateral = 0.0;
                    jalan.mode = 0; 
                    
                    RCLCPP_INFO(get_logger(), "CASE 15 SELESAI: Jarak kanan 2 cm tercapai. ALGORITMA SELESAI!"); 
                }
                break;
            }

            default: {
                jalan.linear = 0.0;
                jalan.angular = 0.0;
                jalan.lateral = 0.0;
                jalan.mode = 0;
                break;
            }
        }
                    
        pub_jalan_->publish(jalan);
        pub_lengan_->publish(lengan); // SETUP LENGAN: Publish lengan bersamaan dengan jalan
    }
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<FSMNode>());
    rclcpp::shutdown();
    return 0;
}