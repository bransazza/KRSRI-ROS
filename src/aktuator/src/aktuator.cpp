#include <rclcpp/rclcpp.hpp>

#include "msgs/msg/jalan.hpp"
#include "msgs/msg/lengan.hpp"

#include <libserial/SerialPort.h>
#include <cstring>

using std::placeholders::_1;
using namespace std::chrono_literals;

class ActuatorNode : public rclcpp::Node
{
public:
    ActuatorNode() : Node("actuator_node")
    {
        // ===============================
        // SUBSCRIBER
        // ===============================
        sub_jalan_ = create_subscription<msgs::msg::Jalan>(
            "/hexapod/jalan",
            10,
            std::bind(&ActuatorNode::jalanCallback, this, _1));

        sub_lengan_ = create_subscription<msgs::msg::Lengan>(
            "/hexapod/lengan",
            10,
            std::bind(&ActuatorNode::lenganCallback, this, _1));

        // ===============================
        // SERIAL INIT
        // ===============================
        try
        {
            serial_.Open("/dev/ttyACM1"); // ⚠️ ganti sesuai ESP aktuator
            serial_.SetBaudRate(LibSerial::BaudRate::BAUD_115200);
            serial_.SetCharacterSize(LibSerial::CharacterSize::CHAR_SIZE_8);
            serial_.SetStopBits(LibSerial::StopBits::STOP_BITS_1);
            serial_.SetParity(LibSerial::Parity::PARITY_NONE);
            serial_.SetFlowControl(LibSerial::FlowControl::FLOW_CONTROL_NONE);

            RCLCPP_INFO(get_logger(), "Serial connected");
        }
        catch (...)
        {
            RCLCPP_ERROR(get_logger(), "Failed to open serial");
        }

        // ===============================
        // TIMER (kaya UDP loop)
        // ===============================
        timer_ = create_wall_timer(
            20ms,
            std::bind(&ActuatorNode::sendData, this));

        RCLCPP_INFO(get_logger(), "Actuator UART Node Started");
    }

    ~ActuatorNode()
    {
        if (serial_.IsOpen())
            serial_.Close();
    }

private:
    // ===============================
    // SERIAL
    // ===============================
    LibSerial::SerialPort serial_;

    // ===============================
    // MSG STORAGE
    // ===============================
    msgs::msg::Jalan jalan_;
    msgs::msg::Lengan lengan_;

    // ===============================
    // BUFFER
    // ===============================
    uint8_t tx_buffer_[32];

    // ===============================
    // ROS
    // ===============================
    rclcpp::Subscription<msgs::msg::Jalan>::SharedPtr sub_jalan_;
    rclcpp::Subscription<msgs::msg::Lengan>::SharedPtr sub_lengan_;
    rclcpp::TimerBase::SharedPtr timer_;

    // ===============================
    // CALLBACK
    // ===============================
    void jalanCallback(const msgs::msg::Jalan::SharedPtr msg)
    {
        jalan_ = *msg;
    }

    void lenganCallback(const msgs::msg::Lengan::SharedPtr msg)
    {
        lengan_ = *msg;
    }

    // ===============================
    // SEND DATA (BINARY)
    // ===============================
    void sendData()
    {
        tx_buffer_[0] = 'A';
        tx_buffer_[1] = 'B';
        tx_buffer_[2] = 'C';

        tx_buffer_[3] = static_cast<uint8_t>(jalan_.mode);

        memcpy(tx_buffer_ + 4, &jalan_.linear, 4);
        memcpy(tx_buffer_ + 8, &jalan_.angular, 4);
        memcpy(tx_buffer_ + 12, &jalan_.lateral, 4);

        tx_buffer_[16] = static_cast<uint8_t>(lengan_.mode);

        int16_t sudut = static_cast<int16_t>(lengan_.sudutputar);
        memcpy(tx_buffer_ + 17, &sudut, 2);

        

        try
        {
            LibSerial::DataBuffer buffer(tx_buffer_, tx_buffer_ + 19);
            serial_.Write(buffer);
            RCLCPP_INFO(get_logger(),"angular =%f", jalan_.angular);
        }
        catch (...)
        {
            RCLCPP_ERROR(get_logger(), "Serial write failed");
        }
    }
};

// ===============================
// MAIN
// ===============================
int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<ActuatorNode>());
    rclcpp::shutdown();
    return 0;
}