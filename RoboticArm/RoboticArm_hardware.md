# Danh sách Linh kiện: Cánh Tay Robot Lắp Ráp (4 Trục)

Dự án này sử dụng kiến trúc **4 Bậc tự do (4 DOF)**: Xoay đế (Base), Vai (Shoulder), Khuỷu tay (Elbow), và Mũi kẹp (Gripper). Dưới đây là danh sách linh kiện phần cứng chi tiết.

## 1. Vi điều khiển & Giao tiếp (Controller)
*   **ESP32 Development Board (38-pin):**
    *   *Chức năng:* Xử lý logic nội suy chuyển động (giúp robot di chuyển mượt mà không bị giật), đồng thời kết nối WiFi để nhận lệnh từ Web App (Teach Pendant).

## 2. Động cơ (Actuators)
Cánh tay robot cần chịu lực đòn bẩy lớn, do đó **không nên dùng servo nhựa (như SG90)** cho các khớp chính.
*   **Động cơ Servo MG996R (Bánh răng kim loại):**
    *   *Số lượng:* 4 cái.
    *   *Thông số:* Lực kéo ~10kg/cm, xoay 180 độ.
    *   *Vị trí lắp:* Đế xoay, Vai, Khuỷu tay, Kẹp. (Nếu cánh tay to, phần "Vai" có thể cần ghép 2 con MG996R song song để đủ lực nâng).

## 3. Khung Cơ Khí (Mechanical Chassis)
*   **Bộ khung Cánh Tay Robot 4 bậc:**
    *   *Khuyên dùng:* Mua các bộ khung nhôm (Alloy Robotic Arm) hoặc khung Mica cắt sẵn bán trên mạng. Khung nhôm sẽ ít bị rung lắc hơn.
    *   Bạn cũng có thể tự in 3D (Tìm từ khóa "eeZybotARM" hoặc "MeArm" trên Thingiverse).
*   **Tay gắp (Gripper/Claw):**
    *   Nên mua loại tay gắp kim loại có sẵn ngàm bắt Servo.
*   **Vòng bi (Bearings):**
    *   Thường đi kèm bộ khung. Cực kỳ quan trọng để đỡ lực cho trục xoay đế (Base), tránh làm gãy trục Servo.

## 4. Hệ thống Nguồn (Power Supply) - CỰC KỲ QUAN TRỌNG
*Lỗi phổ biến nhất khi làm Robot Arm là thiếu nguồn, dẫn đến ESP32 bị reset liên tục hoặc Servo kêu è è nhưng không nhúc nhích.*
*   **Nguồn Tổ Ong (Switching Power Supply) 5V - 10A (hoặc 20A):**
    *   Mỗi con MG996R khi tải nặng có thể ăn dòng lên tới 1.5A - 2.5A. 4 con sẽ cần nguồn ít nhất 10A.
*   **Module Giảm Áp (Tùy chọn nếu dùng Pin Lipo):**
    *   Nếu muốn robot chạy pin (Lipo 3S 11.1V), bắt buộc phải dùng mạch hạ áp (Buck Converter) loại công suất cao (ví dụ module DC-DC 300W 20A) để hạ xuống 5.5V cấp cho Servo.

## 5. Mạch Mở Rộng (Tùy chọn)
*   **Mạch điều khiển Servo 16 kênh PCA9685:**
    *   *Chức năng:* Giao tiếp I2C với ESP32, cung cấp nguồn và tín hiệu PWM chuẩn xác cho Servo. Giúp ESP32 không bị nhiễu điện và dễ dàng cắm dây gọn gàng.

---
### 💡 Lưu ý Lắp Ráp:
Trước khi lắp Servo vào khung, phải dùng code ESP32 hoặc máy test servo để đưa tất cả Servo về **góc 90 độ (vị trí giữa)**. Việc lắp sai góc ban đầu sẽ dẫn đến kẹt cơ khí và cháy động cơ.
