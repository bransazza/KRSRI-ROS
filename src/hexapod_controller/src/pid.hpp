#ifndef WALL_PID_HPP
#define WALL_PID_HPP

class WallPID {
public:
    // Konstruktor untuk inisialisasi konstanta PID dan Setpoint
    WallPID(double kp, double ki, double kd, double setpoint);

    // Fungsi utama untuk menghitung output PID
    double compute(double left1, double left2, double left3, double dt);

    // Reset akumulasi integral dan error (berguna saat pindah state/mode)
    void reset();

private:
    double kp_, ki_, kd_, setpoint_;
    double integral_, prev_error_;
};

#endif // WALL_PID_HPP