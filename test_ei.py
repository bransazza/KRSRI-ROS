import cv2
import os
import numpy as np
from edge_impulse_linux.image import ImageImpulseRunner

MODEL_PATH = "/home/arjuna/KRSRI2026/model.eim"

def main():
    if not os.path.exists(MODEL_PATH):
        print(f"Error: Model file tidak ditemukan di {MODEL_PATH}")
        return

    runner = None
    cap = None

    try:
        # =========================
        # INIT MODEL
        # =========================
        runner = ImageImpulseRunner(MODEL_PATH)
        model_info = runner.init()

        print(f"Model loaded: {model_info['project']['name']}")
        
        input_w = model_info['model_parameters']['image_input_width']
        input_h = model_info['model_parameters']['image_input_height']

        # =========================
        # CAMERA
        # =========================
        cap = cv2.VideoCapture(0)
        cap.set(cv2.CAP_PROP_FRAME_WIDTH, 640)
        cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 480)

        if not cap.isOpened():
            print("Error: Kamera tidak terbuka")
            return

        while True:
            ret, frame = cap.read()
            if not ret:
                continue

            # =========================
            # INFERENCE (AUTO PREPROCESS)
            # =========================
            features, _ = runner.get_features_from_image(frame)
            res = runner.classify(features)

            # =========================
            # DRAWING
            # =========================
            if "result" in res:
                boxes = res["result"].get("bounding_boxes", [])

                h_frame, w_frame, _ = frame.shape

                for obj in boxes:
                    if obj["value"] < 0.5:
                        continue

                    # scaling
                    x = int(obj["x"] * w_frame / input_w)
                    y = int(obj["y"] * h_frame / input_h)
                    w = int(obj["width"] * w_frame / input_w)
                    h = int(obj["height"] * h_frame / input_h)

                    # center point (buat robot nanti 🔥)
                    cx = x + w // 2
                    cy = y + h // 2

                    # draw
                    cv2.rectangle(frame, (x, y), (x + w, y + h), (0, 255, 0), 2)
                    cv2.circle(frame, (cx, cy), 5, (0, 0, 255), -1)

                    label = f"{obj['label']} ({obj['value']:.2f})"
                    cv2.putText(frame, label, (x, y - 10),
                                cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 255, 0), 2)

            cv2.imshow("KRSRI 2026 - Edge Impulse", frame)

            if cv2.waitKey(1) & 0xFF == ord('q'):
                break

    finally:
        if runner:
            runner.stop()
        if cap:
            cap.release()
        cv2.destroyAllWindows()

if __name__ == "__main__":
    main()