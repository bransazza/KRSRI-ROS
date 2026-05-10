#include "pid.hpp"

WallPID::WallPID(double kp, double ki, double kd, double setpoint)
    : kp_(kp), ki_(ki), kd_(kd), setpoint_(setpoint), integral_(0.0), prev_error_(0.0) {}

double WallPID::compute(double left1, double left2, double left3, double dt) {
    // 1. Rata-ratakan 3 sensor kiri untuk menghindari noise jika ada 1 sensor yang 'loncat'
    double current_distance = (left1 + left2 + left3) /3;

    // 2. Hitung Error (Jarak saat ini vs Target 5 cm)
    // Jika current_distance > 5cm, error positif -> Robot harus geser ke kiri (mendekat)
    // Jika current_distance < 5cm, error negatif -> Robot harus geser ke kanan (menjauh)
    double error = current_distance - setpoint_;

    // 3. Proporsional, Integral, Derivative
    integral_ += error * dt;
    
    // Anti-windup sederhana untuk menahan akumulasi integral berlebih
    if (integral_ > 50.0) integral_ = 50.0;
    if (integral_ < -50.0) integral_ = -50.0;

    double derivative = (dt > 0.0) ? (error - prev_error_) / dt : 0.0;

    // 4. Kalkulasi Output
    double output = (kp_ * error) + (ki_ * integral_) + (kd_ * derivative);

    // Simpan error untuk siklus berikutnya
    prev_error_ = error;

    return output;
}

void WallPID::reset() {
    integral_ = 0.0;
    prev_error_ = 0.0;
}