import cv2
import numpy as np
import serial
import time

# ---------------------------------------------------------
# 1. CẤU HÌNH SERIAL ĐỂ GIAO TIẾP VỚI ESP32
# ---------------------------------------------------------
try:
    # Cổng ttyUSB0 hoặc ttyACM0 tùy thuộc vào cáp cắm ESP32
    esp32 = serial.Serial('/dev/ttyUSB0', 115200, timeout=1)
    time.sleep(2) # Chờ ESP32 khởi động
    print("Đã kết nối Serial với ESP32!")
except Exception as e:
    print(f"LỖI KHÔNG TÌM THẤY ESP32: {e}")
    # Nếu test trên máy tính không có ESP32, code vẫn chạy để test Camera
    esp32 = None

# ---------------------------------------------------------
# 2. CẤU HÌNH CAMERA (OPENCV)
# ---------------------------------------------------------
cap = cv2.VideoCapture(0) # 0 là Camera mặc định
cap.set(cv2.CAP_PROP_FRAME_WIDTH, 640)
cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 480)

# Dải màu ĐỎ trong không gian HSV (OpenCV thường chia Đỏ thành 2 dải)
lower_red1 = np.array([0, 120, 70])
upper_red1 = np.array([10, 255, 255])
lower_red2 = np.array([170, 120, 70])
upper_red2 = np.array([180, 255, 255])

# Trạng thái để không gửi lệnh liên tục
is_grabbing = False
last_send_time = time.time()

# ---------------------------------------------------------
# HÀM ÁNH XẠ (MAPPING) TỌA ĐỘ PIXEL SANG GÓC SERVO
# ---------------------------------------------------------
def pixel_to_angles(x, y):
    # Trục Base (0-180 độ) tương ứng với trục X (0-640 pixel) của Camera
    # Giả sử Camera quay ngược, X=0 -> Base=180, X=640 -> Base=0
    base_angle = int(np.interp(x, [0, 640], [180, 0]))
    
    # Trục Shoulder (0-180 độ) tương ứng với trục Y (0-480 pixel)
    # Càng gần cạnh trên camera (y=0) tay với càng xa (shoulder góc nhỏ)
    shoulder_angle = int(np.interp(y, [0, 480], [60, 150]))
    
    # Mặc định cùi chỏ cong một góc cố định để chúc mũi kẹp xuống
    elbow_angle = 120 
    
    return base_angle, shoulder_angle, elbow_angle

def send_to_esp32(base, shoulder, elbow, gripper):
    if esp32 is not None:
        # Chuẩn định dạng gửi: <B:120,S:90,E:120,G:90>
        command = f"<B:{base},S:{shoulder},E:{elbow},G:{gripper}>\n"
        esp32.write(command.encode('utf-8'))
        print(f"Sent: {command.strip()}")

# ---------------------------------------------------------
# VÒNG LẶP XỬ LÝ ẢNH CHÍNH
# ---------------------------------------------------------
print("Bắt đầu quy trình Vision Tracking. Nhấn 'q' để thoát.")

while True:
    ret, frame = cap.read()
    if not ret: break

    # Tiền xử lý ảnh (Làm mờ giảm nhiễu và chuyển sang HSV)
    blurred = cv2.GaussianBlur(frame, (11, 11), 0)
    hsv = cv2.cvtColor(blurred, cv2.COLOR_BGR2HSV)

    # Lọc màu đỏ
    mask1 = cv2.inRange(hsv, lower_red1, upper_red1)
    mask2 = cv2.inRange(hsv, lower_red2, upper_red2)
    mask = mask1 + mask2
    
    # Xóa nhiễu hạt nhỏ
    mask = cv2.erode(mask, None, iterations=2)
    mask = cv2.dilate(mask, None, iterations=2)

    # Tìm viền (Contours) của các vật thể màu đỏ
    contours, _ = cv2.findContours(mask.copy(), cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)

    # Nếu tìm thấy ít nhất 1 vật thể đỏ
    if len(contours) > 0:
        # Tìm vật thể to nhất (tránh nhiễu)
        c = max(contours, key=cv2.contourArea)
        
        # Lấy tâm (X, Y) và bán kính
        ((x, y), radius) = cv2.minEnclosingCircle(c)
        M = cv2.moments(c)
        center = (int(M["m10"] / M["m00"]), int(M["m01"] / M["m00"]))

        # Nếu vật thể đủ lớn (bán kính > 20 pixels)
        if radius > 20:
            # Vẽ vòng tròn vàng lên Camera để đánh dấu
            cv2.circle(frame, (int(x), int(y)), int(radius), (0, 255, 255), 2)
            cv2.circle(frame, center, 5, (0, 0, 255), -1)
            cv2.putText(frame, f"Target: X={int(x)}, Y={int(y)}", (10, 30), cv2.FONT_HERSHEY_SIMPLEX, 0.7, (0,255,0), 2)

            # Chỉ gửi lệnh gắp mỗi 3 giây 1 lần để Robot có thời gian di chuyển
            if not is_grabbing and (time.time() - last_send_time > 3.0):
                is_grabbing = True
                print(">>> Đã khóa mục tiêu! Đang tiến hành gắp...")
                
                # 1. Tính toán góc
                b, s, e = pixel_to_angles(int(x), int(y))
                
                # 2. Ra lệnh mở kẹp, di chuyển tới tọa độ
                send_to_esp32(b, s, e, 45) # G=45 là mở kẹp
                time.sleep(2) # Chờ tay robot đi tới nơi
                
                # 3. Ra lệnh đóng kẹp gắp vật
                send_to_esp32(b, s, e, 120) # G=120 là đóng kẹp
                time.sleep(1)
                
                # 4. Nhấc lên và mang thả vào rổ rác (Tọa độ Home cố định)
                print(">>> Đưa về rổ chứa đồ...")
                send_to_esp32(90, 90, 90, 120) # Đưa lên cao
                time.sleep(2)
                
                # 5. Mở kẹp thả vật
                send_to_esp32(90, 90, 90, 45) 
                
                last_send_time = time.time()
                is_grabbing = False

    # Hiển thị cửa sổ Camera
    cv2.imshow("AI Vision Workspace", frame)

    # Nhấn phím 'q' để thoát
    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

# Dọn dẹp
cap.release()
cv2.destroyAllWindows()
if esp32: esp32.close()
