# Danh sách Nâng cấp Phần cứng: Lidar SLAM AMR

Để nâng cấp chiếc xe bám vạch hiện tại lên thành xe có khả năng tự vẽ bản đồ và điều hướng không cần vạch kẻ, bạn cần bổ sung/thay thế các thiết bị sau.

## 1. Bộ Não Trung Tâm (Master Controller)
*   **Raspberry Pi 4 (Bản 4GB hoặc 8GB RAM):**
    *   *Chức năng:* Chạy hệ điều hành Ubuntu 20.04 và cài đặt ROS 1 Noetic. Pi 4 sẽ xử lý toàn bộ thuật toán nặng như Gmapping (vẽ bản đồ) và DWA Local Planner (né vật cản).
*   **Thẻ nhớ MicroSD 32GB (Class 10 trở lên):** Để cài Ubuntu.

## 2. Cảm biến Môi trường (Environment Sensor)
*   **Lidar 2D - RPLidar A1M8 (hoặc YDLidar X3):**
    *   *Chức năng:* Quét tia laser 360 độ xung quanh xe với bán kính 8-12 mét. Giúp xe "nhìn thấy" tường, bàn ghế và chân người. Lidar sẽ cắm trực tiếp vào cổng USB của Raspberry Pi.

## 3. Nâng Cấp Động Cơ BẮT BUỘC (Actuators Upgrade)
*Lưu ý: Thuật toán SLAM yêu cầu máy tính phải biết xe đã đi được chính xác bao nhiêu cm (Odometry). Nếu không có chức năng này, bản đồ vẽ ra sẽ bị méo và xe sẽ đâm vào tường.*
*   **Động cơ DC Giảm tốc có Encoder (Ví dụ: JGA25-370 Encoder hoặc GA25):**
    *   *Số lượng:* 4 cái (thay thế cho 4 động cơ cũ nếu chưa có Encoder).
    *   *Chức năng:* Đĩa Encoder từ tính gắn ở đuôi động cơ sẽ tạo ra các xung điện (Pulse) khi bánh xe quay. ESP32 sẽ đọc số xung này để tính ra quãng đường đi được.
*   **Mạch điều khiển động cơ L298N (hoặc TB6612FNG):** Giữ nguyên từ dự án cũ.

## 4. Giao tiếp Master - Slave
*   **Cáp USB Type-C (hoặc MicroUSB):**
    *   Dùng để kết nối ESP32 với Raspberry Pi 4. Mọi lệnh điều khiển (`cmd_vel`) từ Pi 4 sẽ truyền qua cáp này xuống ESP32 thông qua giao thức `rosserial`.

## 5. Cấp nguồn (Power Distribution)
Raspberry Pi 4 rất nhạy cảm với sụt áp (Cần chuẩn 5V - 3A).
*   **Mạch hạ áp LM2596 (Dùng riêng cho ESP32 và Motor Driver).**
*   **Mạch hạ áp LM2596 (Chỉnh đúng 5.1V) hoặc Mạch BEC 5V/3A (Dùng riêng để cấp nguồn cho Raspberry Pi 4):** Không dùng chung nguồn 5V của motor với Pi 4 để tránh bị reset khi motor khởi động.
