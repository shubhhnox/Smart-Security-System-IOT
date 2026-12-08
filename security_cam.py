import cv2
import paho.mqtt.client as mqtt
from deepface import DeepFace

BROKER = "broker.hivemq.com"
TOPIC_MOTION = "smart_sec_9988/motion"
TOPIC_RESULT = "smart_sec_9988/result"
AUTH_PHOTO = "authorized.jpg"

def check_face(client):
    print("\nMotion signal mila! Webcam ON ho raha h...")
    cap = cv2.VideoCapture(0)
    
    # Camera warm-up ke liye kuch frames skip
    for _ in range(10):
        ret, frame = cap.read()
    cap.release()

    if not ret:
        print("Webcam error!")
        return

    cv2.imwrite("live_capture.jpg", frame)
    print("Photo click ho gayi. Database se match kar rahe hain...")

    try:
        result = DeepFace.verify(
            img1_path="live_capture.jpg",
            img2_path=AUTH_PHOTO,
            enforce_detection=False
        )
        if result["verified"]:
            print("MATCH FOUND -> Authorized Person!")
            client.publish(TOPIC_RESULT, "AUTH")
        else:
            print("NO MATCH -> Unknown Person! Sending ALERT...")
            client.publish(TOPIC_RESULT, "ALERT")
    except Exception as e:
        print("Error:", e)
        client.publish(TOPIC_RESULT, "ALERT")

def on_connect(client, userdata, flags, reason_code, properties):
    print("Laptop Connected! Wokwi se motion signal ka wait kar raha h...")
    client.subscribe(TOPIC_MOTION)

def on_message(client, userdata, msg):
    if msg.payload.decode() == "MOTION":
        check_face(client)

client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2)
client.on_connect = on_connect
client.on_message = on_message

client.connect(BROKER, 1883, 60)
client.loop_forever()