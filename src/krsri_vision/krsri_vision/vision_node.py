import rclpy
from rclpy.node import Node
from msgs.msg import Detection
import cv2
import os
from edge_impulse_linux.image import ImageImpulseRunner

class KrsriVisionNode(Node):
    def __init__(self):
        super().__init__('vision_node')
        
        # Setup Publisher
        self.publisher_ = self.create_publisher(Detection, 'detection_data', 10)
        
        # Init Parameter
        self.declare_parameter('model_path', '/home/arjuna/KRSRI2026/model.eim')
        self.declare_parameter('debug_mode', True) # Set False saat lomba agar tidak error tanpa monitor
        
        model_path = self.get_parameter('model_path').get_parameter_value().string_value
        self.debug_mode = self.get_parameter('debug_mode').get_parameter_value().bool_value
        
        # Init Edge Impulse Runner
        try:
            self.runner = ImageImpulseRunner(model_path)
            model_info = self.runner.init()
            self.input_w = model_info['model_parameters']['image_input_width']
            self.input_h = model_info['model_parameters']['image_input_height']
            self.get_logger().info(f"Model loaded: {self.input_w}x{self.input_h}")
        except Exception as e:
            self.get_logger().error(f"Gagal meload model Edge Impulse: {e}")
            raise e
        
        # Init Camera
        self.cap = cv2.VideoCapture(0)
        if not self.cap.isOpened():
            self.get_logger().error("Gagal membuka kamera! Cek koneksi USB.")
        
        # Timer 30 Hz
        self.timer = self.create_timer(1.0/30.0, self.timer_callback)
        self.get_logger().info("Vision Node with Custom Msg Started 🔥")

    def timer_callback(self):
        ret, frame = self.cap.read()
        if not ret: 
            return

        # 1. PERBAIKAN WARNA BGR KE RGB UNTUK EDGE IMPULSE
        rgb_frame = cv2.cvtColor(frame, cv2.COLOR_BGR2RGB)

        # Proses menggunakan frame RGB
        features, _ = self.runner.get_features_from_image(rgb_frame)
        res = self.runner.classify(features)

        if "result" in res:
            boxes = res["result"].get("bounding_boxes", [])
            h_frame, w_frame, _ = frame.shape

            for obj in boxes:
                # Filter confidence score (threshold)
                if obj["value"] < 0.5: 
                    continue
                
                # Kalkulasi Koordinat Skala Penuh
                msg = Detection()
                msg.label = obj["label"]
                msg.confidence = float(obj["value"])
                
                # Menggunakan max(0, val) untuk mencegah nilai minus jika bounding box keluar batas
                msg.x = max(0, int(obj["x"] * w_frame / self.input_w))
                msg.y = max(0, int(obj["y"] * h_frame / self.input_h))
                msg.w = int(obj["width"] * w_frame / self.input_w)
                msg.h = int(obj["height"] * h_frame / self.input_h)
                msg.cx = msg.x + (msg.w // 2)
                msg.cy = msg.y + (msg.h // 2)

                # PUBLISH DATA! 🚀
                self.publisher_.publish(msg)

                # Visualisasi (Hanya jalan jika debug_mode == True)
                if self.debug_mode:
                    cv2.rectangle(frame, (msg.x, msg.y), (msg.x + msg.w, msg.y + msg.h), (0, 255, 0), 2)
                    cv2.putText(frame, f'{msg.label} {msg.confidence:.2f}', (msg.x, msg.y - 10), 
                                cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 0), 2)
                    cv2.circle(frame, (msg.cx, msg.cy), 5, (0, 0, 255), -1)

        # Tampilkan Window hanya jika Debug Mode aktif
        if self.debug_mode:
            cv2.imshow("KRSRI Vision", frame)
            cv2.waitKey(1)

    # 2. FUNGSI CLEANUP OTOMATIS SAAT NODE DIMATIKAN
    def destroy_node(self):
        self.get_logger().info("Shutting down Vision Node, releasing resources...")
        if self.cap.isOpened():
            self.cap.release()
        
        if self.debug_mode:
            cv2.destroyAllWindows()
            
        try:
            self.runner.stop()
        except Exception:
            pass
            
        super().destroy_node()

def main(args=None):
    rclpy.init(args=args)
    node = KrsriVisionNode()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        node.get_logger().info("Keyboard Interrupt detected.")
    finally:
        # Panggil destroy_node untuk membersihkan hardware sebelum sistem ROS mati
        node.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main()