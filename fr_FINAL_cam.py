# ============================
# IMPORT LIBRARIES
# ============================
import cv2
import numpy as np
import tensorflow as tf
import requests
import time

# =========================
# CONFIGURATION
# =========================
BLYNK_AUTH = "KkZz-CkjwcGMmAy-8dxnIlM3_xiGK0rG"
# Try "blynk.cloud", "ny3.blynk.cloud", or "fra1.blynk.cloud" depending on your region
BLYNK_SERVER = "blynk.cloud" 
BASE_URL = f"https://{BLYNK_SERVER}/external/api"

# Model Config
MODEL_PATH = "frfr_final_waste_classifier.keras"
# Mapping: 0->Metal, 1->Paper, 2->Plastic (Check your training labels!)
# We need to send: 1=Plastic, 2=Metal, 3=Paper to ESP32
# So we will map them inside the loop.
CLASS_LABELS = ["metal", "paper", "plastic"] 

# =========================
# BLYNK HELPER FUNCTIONS
# =========================
def get_trigger_status():
    """Checks if ESP32 has set V4 to 1 (Trash Detected)"""
    try:
        url = f"{BASE_URL}/get?token={BLYNK_AUTH}&v4"
        response = requests.get(url, timeout=2)
        if response.status_code == 200:
            return response.text.strip() # Returns "0" or "1"
        return "0"
    except Exception as e:
        print(f"Error reading V4: {e}")
        return "0"

def send_classification(result_id):
    """Sends the Result ID (1, 2, 3) to V5"""
    try:
        url = f"{BASE_URL}/update?token={BLYNK_AUTH}&v5={result_id}"
        requests.get(url, timeout=2)
        print(f">>> SENT Command {result_id} to V5")
    except Exception as e:
        print(f"Error sending to V5: {e}")

# =========================
# SETUP
# =========================
print("Loading Model...")
model = tf.keras.models.load_model(MODEL_PATH)
IMG_SIZE = model.input_shape[1]
print(f"Model Loaded. Input Size: {IMG_SIZE}")

cap = cv2.VideoCapture(0)
if not cap.isOpened():
    print("Camera not detected")
    exit()

print("--- SYSTEM READY ---")
print("1. Align camera window.")
print("2. Waiting for IR Trigger (V4)...")

# =========================
# MAIN LOOP
# =========================
try:
    while True:
        ret, frame = cap.read()
        if not ret: break

        # Show the video feed so you can aim the camera
        cv2.imshow("Trash Sorter Eye", frame)
        
        # 1. CHECK FOR TRIGGER (V4)
        # We check this every loop (or you can add a small sleep to save bandwidth)
        trigger = get_trigger_status()

        if trigger == "1":
            print("\n[EVENT] IR Trigger Detected!")
            
            # 2. PREPROCESS IMAGE (Take the current frame)
            img = cv2.resize(frame, (IMG_SIZE, IMG_SIZE))
            img = img.astype("float32") / 255.0
            img = np.expand_dims(img, axis=0)

            # 3. PREDICT
            preds = model.predict(img, verbose=0)
            class_idx = int(np.argmax(preds))
            confidence = float(np.max(preds))
            label_name = CLASS_LABELS[class_idx]
            
            print(f"Detected: {label_name} ({confidence:.2%})")

            # 4. MAP TO ESP32 COMMANDS
            # ESP32 expects: 1=Plastic, 2=Metal, 3=Paper
            # Your Model:    0=metal, 1=paper, 2=plastic (Check this order!)
            
            command_id = 0
            if label_name == "plastic": command_id = 1
            elif label_name == "metal": command_id = 2
            elif label_name == "paper": command_id = 3
            
            # 5. SEND TO ESP32
            send_classification(command_id)

            # 6. WAIT / DEBOUNCE
            # Wait for ESP32 to finish sorting (prevents double-send)
            print("Waiting for mechanism...")
            time.sleep(5) 
            
            # Optional: Reset Trigger Manually (if ESP32 doesn't do it)
            # requests.get(f"{BASE_URL}/update?token={BLYNK_AUTH}&v4=0")
            print("Ready for next item.")

        # Quit button
        if cv2.waitKey(1) & 0xFF == ord('q'):
            break
            
        # Small delay to prevent spamming the API too fast when idle
        # 0.2s is responsive enough
        time.sleep(0.2) 

except KeyboardInterrupt:
    print("Stopped by user.")

# =========================
# CLEANUP
# =========================
cap.release()
cv2.destroyAllWindows()