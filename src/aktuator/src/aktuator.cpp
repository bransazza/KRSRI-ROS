#include "rclcpp/rclcpp.hpp"
#include "msgs/msg/jalan.hpp"
#include "msgs/msg/lengan.hpp"
#include "std_msgs/msg/string.hpp" // WAJIB untuk kirim feedback
#include <fcntl.h>
#include <termios.h>
#include <unistd.h>
#include <cstring>
#include <thread>
#include <chrono>

using namespace std::chrono_literals;

class AktuatorNode : public rclcpp::Node {
public:
    AktuatorNode() : Node("aktuator_node"), serial_fd_(-1) {
        pub_arm_status_ = this->create_publisher<std_msgs::msg::String>("/hexapod/arm_status", 10);
        
        setupSerial();

        sub_jalan_ = this->create_subscription<msgs::msg::Jalan>(
            "/hexapod/jalan", 10, std::bind(&AktuatorNode::jalanCallback, this, std::placeholders::_1));

        sub_lengan_ = this->create_subscription<msgs::msg::Lengan>(
            "/hexapod/lengan", 10, std::bind(&AktuatorNode::lenganCallback, this, std::placeholders::_1));

        timer_ = this->create_wall_timer(50ms, std::bind(&AktuatorNode::timerCallback, this));

        // Jalankan Thread pembaca Serial di latar belakang
        serial_read_thread_ = std::thread(&AktuatorNode::readSerialLoop, this);
        
        RCLCPP_INFO(this->get_logger(), "Aktuator Node Started (Rx/Tx Ready)");
    }

    ~AktuatorNode() {
        if (serial_fd_ != -1) {
            close(serial_fd_);
        }
        if (serial_read_thread_.joinable()) {
            serial_read_thread_.join();
        }
    }

private:
    void setupSerial() {
        serial_fd_ = open("/dev/ttyACM3", O_RDWR | O_NOCTTY | O_NDELAY);
        if (serial_fd_ == -1) {
            RCLCPP_ERROR(this->get_logger(), "Gagal membuka serial port /dev/ttyUSB0");
            return;
        }

        struct termios options;
        tcgetattr(serial_fd_, &options);
        cfsetispeed(&options, B115200);
        cfsetospeed(&options, B115200);
        
        options.c_cflag |= (CLOCAL | CREAD);
        options.c_cflag &= ~PARENB;
        options.c_cflag &= ~CSTOPB;
        options.c_cflag &= ~CSIZE;
        options.c_cflag |= CS8;
        options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG); // RAW MODE
        options.c_oflag &= ~OPOST;

        tcsetattr(serial_fd_, TCSANOW, &options);
        fcntl(serial_fd_, F_SETFL, FNDELAY); 
        RCLCPP_INFO(this->get_logger(), "Serial /dev/ttyUSB0 berhasil dikonfigurasi.");
    }

    // THREAD KHUSUS UNTUK MEMBACA BALASAN DARI ESP32
    void readSerialLoop() { 
        char buffer[256];
        int buffer_index = 0;
        
        while (rclcpp::ok()) {
            if (serial_fd_ != -1) {
                char incoming_byte;
                int n = read(serial_fd_, &incoming_byte, 1);
                
                if (n > 0) {
                    if (incoming_byte == '\n' || incoming_byte == '\r') {
                        if (buffer_index > 0) {
                            buffer[buffer_index] = '\0'; // Tutup string
                            std::string received_msg(buffer);
                            
                            // Jika menerima "ARM_DONE", publish ke ROS
                            if (received_msg == "ARM_DONE") {
                                auto msg = std_msgs::msg::String();
                                msg.data = "DONE";
                                pub_arm_status_->publish(msg);
                                RCLCPP_INFO(this->get_logger(), "📥 Menerima Feedback: ARM_DONE");
                            }
                            buffer_index = 0; // Reset buffer
                        }
                    } else {
                        if (buffer_index < 255) {
                            buffer[buffer_index++] = incoming_byte;
                        }
                    }
                }
            }
            std::this_thread::sleep_for(10ms); // Jangan monopoli CPU
        }
    }

    void jalanCallback(const msgs::msg::Jalan::SharedPtr msg) {
        jalan_data_ = *msg;
    }

    void lenganCallback(const msgs::msg::Lengan::SharedPtr msg) {
        lengan_data_ = *msg;
    }

    void timerCallback() {
        if (serial_fd_ == -1) return;

        uint8_t buffer[19];
        buffer[0] = 'A';
        buffer[1] = 'B';
        buffer[2] = 'C';
        buffer[3] = jalan_data_.mode;

        memcpy(&buffer[4], &jalan_data_.linear, 4);
        memcpy(&buffer[8], &jalan_data_.angular, 4);
        memcpy(&buffer[12], &jalan_data_.lateral, 4);

        buffer[16] = lengan_data_.mode;

        int16_t sudut = static_cast<int16_t>(lengan_data_.sudutputar);
        memcpy(&buffer[17], &sudut, 2);

        write(serial_fd_, buffer, 19);
    }

    int serial_fd_;
    std::thread serial_read_thread_;
    
    msgs::msg::Jalan jalan_data_;
    msgs::msg::Lengan lengan_data_;

    rclcpp::Subscription<msgs::msg::Jalan>::SharedPtr sub_jalan_;
    rclcpp::Subscription<msgs::msg::Lengan>::SharedPtr sub_lengan_;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pub_arm_status_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<AktuatorNode>());
    rclcpp::shutdown();
    return 0;
}