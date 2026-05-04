# Danh sách linh kiện cho Ball Balancing Robot (Ballbot)

Dự án Ballbot (Robot tự thăng bằng trên một quả bóng) đòi hỏi sự kết hợp giữa cơ khí chính xác, mạch điều khiển tốc độ cao và thuật toán PID/LQR. Dưới đây là danh sách các thiết bị và linh kiện cần thiết:

## 1. Linh kiện điện tử & Điều khiển (Electronics)

*   **Vi điều khiển (Microcontroller):** 
    *   **Khuyên dùng:** ESP32 hoặc Teensy 4.0. (ESP32 có lợi thế là tích hợp sẵn WiFi/Bluetooth để kết nối với Web App điều khiển).
    *   *Lý do:* Cần tốc độ xử lý nhanh để tính toán thuật toán thăng bằng (PID hoặc LQR) với tần số lấy mẫu cao (thường > 100Hz).
*   **Cảm biến quán tính (IMU - Inertial Measurement Unit):**
    *   **Khuyên dùng:** MPU6050 (6 trục) hoặc BNO085 / MPU9250 (9 trục - tốt hơn để tránh trôi dạt góc).
    *   *Chức năng:* Đo góc nghiêng (Pitch, Roll) và gia tốc của robot để báo về vi điều khiển.
*   **Mạch điều khiển động cơ (Motor Driver):**
    *   Nếu dùng động cơ bước (Stepper): 3 module A4988 hoặc TMC2208 (chạy êm hơn).
    *   Nếu dùng động cơ DC có Encoder: L298N hoặc mạch TB6612FNG, kết hợp mạch đọc Encoder.
*   **Nguồn cấp (Power Supply):**
    *   **Pin Lipo:** 3S (11.1V) dung lượng khoảng 1500mAh - 2200mAh, dòng xả cao (>= 25C).
    *   **Mạch hạ áp (Buck Converter):** LM2596 (Hạ từ 11.1V xuống 5V để cấp cho ESP32 và cảm biến).

## 2. Phần cứng cơ khí (Mechanical Parts)

*   **Động cơ (Motors):** Cần 3 động cơ đặt chênh nhau góc 120 độ.
    *   **Khuyên dùng:** Động cơ bước NEMA 17. (Dễ điều khiển góc quay chính xác và cung cấp mô-men xoắn đủ lớn ở tốc độ thấp).
*   **Bánh xe đa hướng (Omni Wheels):**
    *   Số lượng: 3 cái (Đường kính khoảng 50mm - 60mm).
    *   *Lưu ý:* Tránh dùng bánh Mecanum, phải dùng Omni Wheels để truyền lực ma sát xoay tròn lên quả bóng.
*   **Khung Robot (Chassis):**
    *   Các tấm đế Acrylic (Mica) cắt Laser hoặc khung Inox 3D-printed. Gồm ít nhất 2-3 tầng (tầng để pin, tầng mạch điều khiển, tầng gắn motor).
*   **Quả bóng thăng bằng (Balancing Ball):**
    *   Quả bóng Bowling nhỏ, bóng rổ mini, hoặc bóng cao su đặc. Kích thước tỷ lệ thuận với kích thước bánh Omni. Bóng cần có độ bám dính tốt với bánh Omni và đủ nặng/cứng để không bị lún móp.
*   **Ốc vít & Phụ kiện:**
    *   Trụ đồng (Standoffs) M3 (nhiều kích thước).
    *   Ốc vít, đai ốc M3.
    *   Dây cắm testboard (Jumper wires), dây điện Silicon AWG.

## 3. Công cụ & Dụng cụ hỗ trợ (Tools)

*   Máy hàn thiếc, cuộn thiếc hàn, nhựa thông.
*   Đồng hồ vạn năng (Multimeter).
*   Tua vít, kìm cắt, kìm tuốt dây.
*   (Tùy chọn) Máy in 3D để in các ngàm kẹp giữ động cơ và khung vỏ robot.

## 4. Phần mềm & Giao thức (Software)

*   **Firmware:** Lập trình C/C++ trên Arduino IDE hoặc PlatformIO. Cần thư viện đo góc (MPU6050/BNO055) và thư viện điều khiển PID.
*   **Giao thức kết nối:** WebSocket (qua WiFi) hoặc Web Bluetooth API để giao tiếp giữa ESP32 và ứng dụng Web Dashboard.
