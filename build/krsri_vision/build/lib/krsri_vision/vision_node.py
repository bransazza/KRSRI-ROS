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
        
        # Init Model
        self.declare_parameter('model_path', '/home/arjuna/KRSRI2026/model.eim')
        model_path = self.get_parameter('model_path').get_parameter_value().string_value
        
        self.runner = ImageImpulseRunner(model_path)
        model_info = self.runner.init()
        self.input_w = model_info['model_parameters']['image_input_width']
        self.input_h = model_info['model_parameters']['image_input_height']
        
        self.cap = cv2.VideoCapture(0)
        self.timer = self.create_timer(1.0/30.0, self.timer_callback)
        self.get_logger().info("Vision Node with Custom Msg Started 🔥")

    def timer_callback(self):
        ret, frame = self.cap.read()
        if not ret: return

        features, _ = self.runner.get_features_from_image(frame)
        res = self.runner.classify(features)

        if "result" in res:
            boxes = res["result"].get("bounding_boxes", [])
            h_frame, w_frame, _ = frame.shape

            for obj in boxes:
                if obj["value"] < 0.5: continue
                
                # Kalkulasi Koordinat
                msg = Detection()
                msg.label = obj["label"]
                msg.confidence = float(obj["value"])
                msg.x = int(obj["x"] * w_frame / self.input_w)
                msg.y = int(obj["y"] * h_frame / self.input_h)
                msg.w = int(obj["width"] * w_frame / self.input_w)
                msg.h = int(obj["height"] * h_frame / self.input_h)
                msg.cx = msg.x + (msg.w // 2)
                msg.cy = msg.y + (msg.h // 2)

                # PUBLISH DATA! 🚀
                self.publisher_.publish(msg)

                # Visualisasi (Opsional)
                cv2.rectangle(frame, (msg.x, msg.y), (msg.x + msg.w, msg.y + msg.h), (0, 255, 0), 2)
                cv2.circle(frame, (msg.cx, msg.cy), 5, (0, 0, 255), -1)

        cv2.imshow("KRSRI Vision", frame)
        cv2.waitKey(1)

# ... (main function tetap sama)

def main(args=None):
    rclpy.init(args=args)
    node = KrsriVisionNode()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main()