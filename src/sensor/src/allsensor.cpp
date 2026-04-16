#include "rclcpp/rclcpp.hpp"

#include "msgs/msg/cmps.hpp"
#include "msgs/msg/wallpid.hpp"
#include "msgs/msg/tof.hpp"

#include <libserial/SerialPort.h>
#include <cstring>

using namespace std::chrono_literals;

class SensorNode : public rclcpp::Node
{
public:
    SensorNode() : Node("sensor_node")
    {
        pub_cmps_ = create_publisher<msgs::msg::Cmps>("/hexapod/cmps", 10);
        pub_wall_ = create_publisher<msgs::msg::Wallpid>("/hexapod/wall", 10);
        pub_tof_ = create_publisher<msgs::msg::Tof>("/hexapod/tof", 10);

        try
        {
            serial_.Open("/dev/ttyACM0");
            serial_.SetBaudRate(LibSerial::BaudRate::BAUD_115200);
        }
        catch (...)
        {
            RCLCPP_ERROR(get_logger(), "Failed to open serial");
        }

        timer_ = create_wall_timer(20ms, std::bind(&SensorNode::readSerial, this));

        RCLCPP_INFO(get_logger(), "Sensor UART Node Started (BINARY)");
    }

private:
    LibSerial::SerialPort serial_;

    rclcpp::Publisher<msgs::msg::Cmps>::SharedPtr pub_cmps_;
    rclcpp::Publisher<msgs::msg::Wallpid>::SharedPtr pub_wall_;
    rclcpp::Publisher<msgs::msg::Tof>::SharedPtr pub_tof_;

    rclcpp::TimerBase::SharedPtr timer_;

    uint8_t rx_buffer_[64];

    void readSerial()
    {
        while (serial_.GetNumberOfBytesAvailable() > 0)
        {
            uint8_t byte;

            LibSerial::DataBuffer temp;
            serial_.Read(temp, 1);
            byte = temp[0];

            // SHIFT BUFFER
            rx_buffer_[0] = rx_buffer_[1];
            rx_buffer_[1] = rx_buffer_[2];
            rx_buffer_[2] = byte;

            // CEK HEADER ABC
            if (rx_buffer_[0] == 'A' &&
                rx_buffer_[1] == 'B' &&
                rx_buffer_[2] == 'C')
            {
                // BACA SISA DATA
                LibSerial::DataBuffer data;
                serial_.Read(data, 44); // sisa 47-3

                for (int i = 0; i < 44; i++)
                    rx_buffer_[3 + i] = data[i];

                // ===============================
                // PARSE DATA
                // ===============================
                msgs::msg::Cmps cmps_msg;
                msgs::msg::Wallpid wall_msg;
                msgs::msg::Tof tof_msg;

                memcpy(&cmps_msg.yaw, rx_buffer_ + 3, 4);
                memcpy(&cmps_msg.pitch, rx_buffer_ + 7, 4);
                memcpy(&cmps_msg.roll, rx_buffer_ + 11, 4);

                for (int i = 0; i < 3; i++)
                    memcpy(&wall_msg.left[i], rx_buffer_ + 15 + i * 4, 4);

                for (int i = 0; i < 3; i++)
                    memcpy(&wall_msg.right[i], rx_buffer_ + 27 + i * 4, 4);

                memcpy(&tof_msg.front, rx_buffer_ + 39, 4);
                memcpy(&tof_msg.back, rx_buffer_ + 43, 4);

                pub_cmps_->publish(cmps_msg);
                pub_wall_->publish(wall_msg);
                pub_tof_->publish(tof_msg);

                RCLCPP_INFO(get_logger(),
                            "CMPS: Y=%.2f P=%.2f R=%.2f | WALL L: %.1f %.1f %.1f | R: %.1f %.1f %.1f | TOF: %.2f %.2f",
                            cmps_msg.yaw,
                            cmps_msg.pitch,
                            cmps_msg.roll,
                            wall_msg.left[0], wall_msg.left[1], wall_msg.left[2],
                            wall_msg.right[0], wall_msg.right[1], wall_msg.right[2],
                            tof_msg.front,
                            tof_msg.back);
            }
        }
    }
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<SensorNode>());
    rclcpp::shutdown();
    return 0;
}