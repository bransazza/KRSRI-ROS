import tkinter as tk
import subprocess
import threading
import os
import signal

class HexapodHMI:
    def __init__(self, root):
        self.root = root
        self.root.title("ARJUNA JUARA - MISSION CONTROL")
        self.root.geometry("1200x500") # Diperlebar agar muat 4 monitor

        self.processes = []

        # ===============================
        # BUTTON FRAME
        # ===============================
        frame_btn = tk.Frame(root)
        frame_btn.pack(pady=10)

        # Tombol 1: Mode FSM Utama (Hybrid Vision + PID)
        self.btn_fsm = tk.Button(
            frame_btn, text="RUN FSM FULL", bg="green", fg="white",
            width=15, font=("Arial", 10, "bold"), command=self.mode_fsm
        )
        self.btn_fsm.pack(side=tk.LEFT, padx=10)

        # Tombol 2: Mode Wall PID Test
        self.btn_wall = tk.Button(
            frame_btn, text="RUN WALL PID", bg="blue", fg="white",
            width=15, font=("Arial", 10, "bold"), command=self.mode_wall_pid
        )
        self.btn_wall.pack(side=tk.LEFT, padx=10)

        # Tombol 3: Mode Vision Test (Hanya Kamera)
        self.btn_vision = tk.Button(
            frame_btn, text="TEST VISION", bg="purple", fg="white",
            width=15, font=("Arial", 10, "bold"), command=self.mode_vision
        )
        self.btn_vision.pack(side=tk.LEFT, padx=10)

        # Tombol 4: STOP SEMUA
        self.btn_stop = tk.Button(
            frame_btn, text="STOP ALL", bg="red", fg="white",
            width=15, font=("Arial", 10, "bold"), command=self.stop_system
        )
        self.btn_stop.pack(side=tk.LEFT, padx=10)

        # ===============================
        # MONITOR FRAME (4 Kolom)
        # ===============================
        frame_monitor = tk.Frame(root)
        frame_monitor.pack(fill=tk.BOTH, expand=True)

        for i in range(4):
            frame_monitor.columnconfigure(i, weight=1)

        self.sensor_text = self.create_monitor(frame_monitor, "SENSOR NODE", 0)
        self.actuator_text = self.create_monitor(frame_monitor, "ACTUATOR NODE", 1)
        self.vision_text = self.create_monitor(frame_monitor, "VISION NODE", 2)
        self.fsm_text = self.create_monitor(frame_monitor, "MAIN LOGIC (FSM)", 3)

    # ===============================
    # CREATE MONITOR
    # ===============================
    def create_monitor(self, parent, title, col):
        frame = tk.Frame(parent)
        frame.grid(row=0, column=col, sticky="nsew", padx=2, pady=2)

        label = tk.Label(frame, text=title, font=("Arial", 10, "bold"), bg="lightgray")
        label.pack(fill=tk.X)

        text = tk.Text(frame, bg="black", fg="lime", font=("Consolas", 9))
        text.pack(fill=tk.BOTH, expand=True)

        return text

    # ===============================
    # MODES (SKENARIO LAUNCH)
    # ===============================
    def mode_fsm(self):
        self.stop_system() # Hentikan node sebelumnya jika ada
        print("MENGAKTIFKAN MODE FSM FULL...")
        self.run_node("hexapod_sensor", "sensor_uart_node", self.sensor_text)
        self.run_node("aktuator", "actuator_uart_node", self.actuator_text)
        self.run_node("krsri_vision", "vision_node", self.vision_text)
        self.run_node("hexapod_controller", "fsm_node", self.fsm_text)

    def mode_wall_pid(self):
        self.stop_system() 
        print("MENGAKTIFKAN MODE TEST WALL PID...")
        self.run_node("hexapod_sensor", "sensor_uart_node", self.sensor_text)
        self.run_node("aktuator", "actuator_uart_node", self.actuator_text)
        self.run_node("hexapod_controller", "wall_pid_test_node", self.fsm_text)

    def mode_vision(self):
        self.stop_system()
        print("MENGAKTIFKAN MODE TEST KAMERA SAJA...")
        self.run_node("krsri_vision", "vision_node", self.vision_text)

    # ===============================
    # CORE EXECUTOR
    # ===============================
    def run_node(self, package, executable, textbox):
        def target():
            try:
                textbox.insert(tk.END, f"--- STARTING: {executable} ---\n")
                
                process = subprocess.Popen(
                    [
                        "bash", "-c",
                        f"source /home/arjuna/KRSRI2026/install/setup.bash && ros2 run {package} {executable}"
                    ],
                    stdout=subprocess.PIPE,
                    stderr=subprocess.STDOUT,
                    text=True,
                    preexec_fn=os.setsid # PENTING: Agar saat di-kill, seluruh child process ikut mati
                )

                self.processes.append(process)

                for line in iter(process.stdout.readline, ''):
                    textbox.insert(tk.END, line)
                    textbox.see(tk.END)

            except Exception as e:
                textbox.insert(tk.END, f"\n[ERROR]: {e}\n")

        thread = threading.Thread(target=target, daemon=True)
        thread.start()

    # ===============================
    # STOP SYSTEM & CLEANUP
    # ===============================
    def stop_system(self, closing_app=False):
        print("MEMATIKAN SEMUA NODE ROS 2...")

        for p in self.processes:
            try:
                # Mematikan seluruh process group (termasuk ros2) bukan cuma bash-nya
                os.killpg(os.getpgid(p.pid), signal.SIGTERM)
            except Exception as e:
                pass

        self.processes = []
        
        # Bersihkan layar monitor
        if not closing_app:
            self.sensor_text.delete('1.0', tk.END)
            self.actuator_text.delete('1.0', tk.END)
            self.vision_text.delete('1.0', tk.END)
            self.fsm_text.delete('1.0', tk.END)

    def on_closing(self):
        self.stop_system(closing_app=True)
        self.root.destroy()

# ===============================
# MAIN
# ===============================
if __name__ == "__main__":
    root = tk.Tk()
    app = HexapodHMI(root)
    root.protocol("WM_DELETE_WINDOW", app.on_closing) # Tangkap event silang (X) pojok kanan atas
    root.mainloop()