# Danh sách Linh kiện: Robot Vận Chuyển (Delivery AMR)

Dựa trên phương án **Line Tracking (Dò vạch) kết hợp Thẻ RFID (Định vị)** và sử dụng **Bánh xe Mecanum**, dưới đây là danh sách linh kiện cần thiết để chế tạo Robot Vận Chuyển.

## 1. Vi điều khiển & Giao tiếp (Controller & Comms)
*   **ESP32 Development Board (Khuyên dùng ESP32 38-pin):**
    *   *Lý do:* Có sẵn WiFi để kết nối liên tục với Web Dashboard (nhận lệnh gọi xe, báo cáo vị trí). Đủ số chân I/O để cắm 4 động cơ và nhiều cảm biến.

## 2. Cảm biến (Sensors)
*   **Module Đọc Thẻ RFID RC522:**
    *   *Số lượng:* 1 module gắn dưới gầm xe.
    *   *Chức năng:* Khi xe chạy ngang qua các thẻ RFID (được dán dưới sàn tại các điểm giao cắt hoặc trước bàn làm việc), xe sẽ biết chính xác nó đang ở trạm nào.
*   **Thẻ RFID (Dạng xu trắng hoặc Sticker):**
    *   *Số lượng:* Phụ thuộc vào số điểm dừng (Ví dụ: 10 thẻ cho 10 bàn).
*   **Cảm biến Dò Vạch (Line Tracking Sensor):**
    *   *Khuyên dùng:* Thanh 5 bóng dò line (TCRT5000) hoặc 5 cảm biến hồng ngoại độc lập.
    *   *Chức năng:* Giúp robot luôn đi đúng đường băng keo dán trên sàn, sử dụng thuật toán PID để chạy mượt mà không bị lạng lách.
*   **Cảm biến Siêu âm HC-SR04 (Tùy chọn):**
    *   *Chức năng:* Gắn phía trước để dừng khẩn cấp nếu có người chắn ngang đường.

## 3. Hệ thống Truyền động (Drivetrain)
*   **Bánh xe Mecanum:**
    *   *Số lượng:* 4 bánh (Đường kính 60mm hoặc 80mm). Chú ý mua đúng bộ (2 bánh Left, 2 bánh Right) để xe có thể trượt ngang.
*   **Động cơ DC giảm tốc (DC Gear Motor):**
    *   *Khuyên dùng:* Động cơ JGA25-370 hoặc TT Motor (có Encoder càng tốt, nhưng nếu dùng dò line thì Encoder không bắt buộc).
    *   *Số lượng:* 4 động cơ.
*   **Mạch điều khiển động cơ (Motor Driver):**
    *   *Khuyên dùng:* 2 mạch L298N (mỗi mạch tải 2 motor) hoặc 1 mạch tích hợp điều khiển 4 kênh.
    *   *Lưu ý:* Phải có khả năng điều khiển PWM để thay đổi tốc độ từng bánh độc lập.

## 4. Nguồn điện (Power)
*   **Pin LiPo 3S (11.1V) hoặc 2 Pin 18650 (7.4V):**
    *   Dung lượng khoảng 2200mAh - 3000mAh.
*   **Mạch hạ áp (Buck Converter) LM2596:**
    *   *Chức năng:* Hạ áp từ nguồn Pin xuống đúng 5V để cấp nguồn an toàn cho ESP32 và các cảm biến. Không cắm thẳng nguồn 11V vào ESP32!

## 5. Khung gầm & Cơ khí (Chassis)
*   **Khung Robot 2 tầng hoặc 3 tầng:**
    *   Có thể dùng mica (Acrylic) cắt CNC hoặc nhôm định hình. Tầng dưới chứa động cơ và pin, tầng giữa chứa mạch, tầng trên cùng là khay để ly cà phê/tài liệu.
*   **Trụ đồng, ốc vít M3.**

---
### 💡 Mẹo Lắp Ráp:
Bánh xe Mecanum phải được lắp theo sơ đồ hình chữ X (nhìn từ dưới gầm xe lên, các con lăn trên bánh xe hướng vào tâm xe). Nếu lắp sai, xe sẽ không thể đi ngang hoặc xoay đúng hướng.
