# Hướng Dẫn Cài Đặt Toàn Diện: AI Vision Robotic Arm

Tài liệu này sẽ hướng dẫn bạn từng bước từ lúc mua linh kiện về cho đến khi cánh tay robot có thể tự động gắp vật thể bằng AI.

---

## BƯỚC 1: CHUẨN BỊ VÀ LẮP RÁP PHẦN CỨNG

1. **Khung Cánh Tay Robot (4 Trục):** Lắp ráp bộ khung cơ khí, gắn 4 động cơ Servo MG996R vào các khớp (Base, Shoulder, Elbow, Gripper).
2. **Nguồn Điện (Rất Quan Trọng):** 
   - Đấu nối Nguồn Tổ Ong (5V - 10A) vào ESP32 và cáp nguồn của 4 Servo. 
   - **Lưu ý:** Tuyệt đối không lấy nguồn 5V từ chân 5V của Raspberry Pi để nuôi Servo, sẽ làm cháy Pi ngay lập tức. Phải cấp nguồn ngoài riêng biệt cho Servo, nhưng nhớ nối chung chân GND (Mass) giữa Nguồn tổ ong và ESP32.
3. **Giá đỡ Camera:** Thiết kế một thanh đỡ để gắn Webcam (Logitech C270 hoặc Pi Camera) chĩa thẳng từ trên xuống mặt bàn.

---

## BƯỚC 2: NẠP CODE CHO VI ĐIỀU KHIỂN ESP32

1. Mở phần mềm **Arduino IDE** trên máy tính cá nhân của bạn (PC/Laptop).
2. Cài đặt thư viện `ESP32Servo` (Vào Sketch -> Include Library -> Manage Libraries -> Gõ "ESP32Servo" và Install).
3. Mở file `ESP32_Firmware/AI_Arm_Slave.ino` mà tôi đã viết cho bạn.
4. Cắm cáp USB nối ESP32 với máy tính. Chọn đúng Board "ESP32 Dev Module" và đúng cổng COM.
5. Nhấn nút **Upload** (Mũi tên ngang) để nạp code. 
6. Rút cáp USB ra khỏi máy tính PC.

---

## BƯỚC 3: CÀI ĐẶT HỆ ĐIỀU HÀNH CHO RASPBERRY PI 4

Nếu Pi 4 của bạn chưa có hệ điều hành:
1. Tải phần mềm **Raspberry Pi Imager** trên máy tính PC.
2. Cắm thẻ nhớ MicroSD (>= 16GB) vào máy tính.
3. Mở Pi Imager:
   - *Operating System:* Chọn **Raspberry Pi OS (64-bit)** (Hoặc Ubuntu 20.04/22.04 đều được).
   - *Storage:* Chọn thẻ nhớ MicroSD.
   - Bấm nút cài đặt (Răng cưa) để nhập sẵn tên WiFi nhà bạn và mật khẩu, đồng thời bật **SSH**.
4. Bấm **Write**. Chờ xong thì rút thẻ nhớ ra cắm vào Raspberry Pi 4.
5. Cấp nguồn (Nguồn sạc chuẩn 5V-3A Type-C) cho Pi 4 khởi động.

---

## BƯỚC 4: CÀI ĐẶT MÔI TRƯỜNG AI (OPENCV) TRÊN PI 4

Cắm màn hình, chuột, bàn phím vào Pi 4 (hoặc SSH từ xa). Mở chương trình **Terminal (Ctrl+Alt+T)** và gõ lần lượt các lệnh sau:

**1. Cập nhật hệ thống (Mất khoảng 5-10 phút):**
```bash
sudo apt-get update
sudo apt-get upgrade -y
```

**2. Cài đặt thư viện xử lý ảnh OpenCV cho Python:**
```bash
sudo apt-get install python3-opencv -y
```

**3. Cài đặt thư viện giao tiếp Serial để gửi lệnh xuống ESP32:**
```bash
pip3 install pyserial numpy
```

*(Nếu báo lỗi liên quan đến PEP 668 khi dùng lệnh pip3, hãy dùng lệnh thay thế: `sudo apt install python3-serial numpy`)*

---

## BƯỚC 5: KẾT NỐI HỆ THỐNG (WIRING)

1. Cắm **Webcam USB** vào cổng USB 3.0 (Màu xanh dương) trên Raspberry Pi 4.
2. Dùng cáp USB nối cổng USB trên **ESP32** trực tiếp vào cổng USB 2.0 (Màu đen) trên **Raspberry Pi 4**. (Sợi cáp này vừa đóng vai trò truyền dữ liệu Serial, vừa cấp nguồn điều khiển 3.3V cho nhân ESP32 hoạt động).
3. Bật điện **Nguồn Tổ Ong** để cấp điện riêng cho 4 Servo.
4. Trải một tờ giấy A4 trắng làm phông nền dưới mặt bàn, đặt một vật thể màu Đỏ (như cục lego) lên tờ giấy.

---

## BƯỚC 6: CHẠY PHẦN MỀM VÀ TẬN HƯỞNG

Trên Raspberry Pi 4, copy thư mục `Pi4_Software` có chứa file `vision_tracker.py` ra Desktop.

Mở Terminal tại Desktop và chạy lệnh:
```bash
python3 vision_tracker.py
```

**Hiện tượng xảy ra:**
1. Cửa sổ Camera sẽ bật lên trên màn hình Pi 4.
2. Trong Terminal sẽ in ra dòng chữ: *"Đã kết nối Serial với ESP32!"*
3. Bạn dùng tay di chuyển vật thể màu đỏ trên bàn, bạn sẽ thấy vòng tròn màu Vàng bám theo vật thể trên màn hình (Tracking).
4. Sau 3 giây giữ im vật thể, Terminal báo *">>> Đã khóa mục tiêu! Đang tiến hành gắp..."*.
5. Cánh tay Robot ESP32 sẽ tự động lao xuống, gắp vật màu đỏ và vứt đi!

### 🛠 Xử lý Sự Cố Thường Gặp (Troubleshooting):
*   **Lỗi "LỖI KHÔNG TÌM THẤY ESP32"**: Nghĩa là Pi 4 không nhận ra cổng Serial của ESP32. Hãy chạy lệnh `ls /dev/ttyUSB*` trên Terminal. Nếu kết quả ra `/dev/ttyUSB1`, hãy mở file `vision_tracker.py` và sửa dòng 10 thành `esp32 = serial.Serial('/dev/ttyUSB1', 115200, timeout=1)`.
*   **Robot gắp trượt vị trí**: Đoạn code Mapping `pixel_to_angles()` đang dùng thông số giả lập. Bạn cần lấy thước đo và cân chỉnh lại hai hàm `np.interp` cho khớp với góc thực tế của tay robot nhà bạn.
*   **ESP32 tự khởi động lại (Reset liên tục)**: 100% do thiếu nguồn cấp cho Servo. Kiểm tra lại nguồn Tổ ong 5V. Mạch Nguồn và Mạch ESP32 phải nối chung chân GND.
