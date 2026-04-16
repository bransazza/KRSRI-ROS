import tkinter as tk
import subprocess
import threading
import os
import signal

class HexapodHMI:
    def __init__(self, root):
        self.root = root
        self.root.title("ARJUNA JUARA")
        self.root.geometry("1000x500")

        # ===============================
        # PROCESS STORAGE (WAJIB)
        # ===============================
        self.processes = []

        # ===============================
        # BUTTON FRAME
        # ===============================
        frame_btn = tk.Frame(root)
        frame_btn.pack(pady=10)

        self.start_btn = tk.Button(
            frame_btn, text="START", bg="green", fg="white",
            width=12, command=self.start_system
        )
        self.start_btn.pack(side=tk.LEFT, padx=10)

        self.stop_btn = tk.Button(
            frame_btn, text="STOP", bg="red", fg="white",
            width=12, command=self.stop_system
        )
        self.stop_btn.pack(side=tk.LEFT, padx=10)

        # ===============================
        # MONITOR FRAME
        # ===============================
        frame_monitor = tk.Frame(root)
        frame_monitor.pack(fill=tk.BOTH, expand=True)

        # bikin 3 kolom fleksibel
        for i in range(3):
            frame_monitor.columnconfigure(i, weight=1)

        self.sensor_text = self.create_monitor(frame_monitor, "SENSOR", 0)
        self.fsm_text = self.create_monitor(frame_monitor, "FSM", 1)
        self.actuator_text = self.create_monitor(frame_monitor, "ACTUATOR", 2)

    # ===============================
    # CREATE MONITOR
    # ===============================
    def create_monitor(self, parent, title, col):
        frame = tk.Frame(parent)
        frame.grid(row=0, column=col, sticky="nsew")

        label = tk.Label(frame, text=title, font=("Arial", 12, "bold"))
        label.pack()

        text = tk.Text(frame)
        text.pack(fill=tk.BOTH, expand=True)

        return text

    # ===============================
    # START SYSTEM
    # ===============================
    def start_system(self):
        print("STARTING SYSTEM...")

        self.run_node("hexapod_sensor", "sensor_uart_node", self.sensor_text)
        self.run_node("hexapod_controller", "fsm_node", self.fsm_text)
        self.run_node("aktuator", "actuator_uart_node", self.actuator_text)

    def run_node(self, package, executable, textbox):
        def target():
            try:
                print(f"RUNNING: {package} {executable}")

                process = subprocess.Popen(
                    [
                        "bash", "-c",
                        f"source /home/arjuna/KRSRI2026/install/setup.bash && ros2 run {package} {executable}"
                    ],
                    stdout=subprocess.PIPE,
                    stderr=subprocess.STDOUT,
                    text=True
                )

                self.processes.append(process)

                for line in process.stdout:
                    textbox.insert(tk.END, line)
                    textbox.see(tk.END)

            except Exception as e:
                textbox.insert(tk.END, f"ERROR: {e}\n")

        thread = threading.Thread(target=target, daemon=True)
        thread.start()

    # ===============================
    # STOP SYSTEM
    # ===============================
    def stop_system(self):
        print("STOPPING SYSTEM...")

        for p in self.processes:
            try:
                os.kill(p.pid, signal.SIGKILL)
            except:
                pass

        self.processes = []

        self.root.destroy()


# ===============================
# MAIN
# ===============================
if __name__ == "__main__":
    root = tk.Tk()
    app = HexapodHMI(root)
    root.mainloop()