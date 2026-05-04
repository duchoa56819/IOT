# Thiết lập Hệ thống: Cánh Tay Robot + AI Vision

Tài liệu này hướng dẫn bạn cách thiết lập môi trường phần cứng và phần mềm để Raspberry Pi 4 có thể "nhìn" và điều khiển Cánh tay Robot ESP32 gắp vật.

## 1. Nâng cấp Phần Cứng
*   **Raspberry Pi 4 (2GB RAM trở lên):** Đã cài đặt hệ điều hành Raspberry Pi OS (hoặc Ubuntu).
*   **Webcam USB (VD: Logitech C270) hoặc Pi Camera Module:**
    *   *Cách thiết lập:* Gắn camera lên một giá đỡ chĩa thẳng góc từ trên xuống (Top-down view) bao quát toàn bộ khu vực làm việc (Workspace) của cánh tay robot.
*   **Cánh tay Robot ESP32 (Từ dự án trước):** Vẫn sử dụng 4 Servo MG996R và nguồn tổ ong 5V.
*   **Cáp USB Type-C/MicroUSB:** Kết nối cổng USB của Raspberry Pi 4 vào cổng nạp code của ESP32. Chúng ta sẽ dùng đường này để gửi lệnh Serial tốc độ cao.

## 2. Thiết lập Môi trường Làm việc (Workspace)
Để thuật toán Computer Vision hoạt động chính xác nhất (Tránh nhiễu bóng đổ, nhiễu màu):
1.  **Phông nền:** Trải một tấm giấy/vải màu Trắng hoặc Xanh Lá Cây làm nền dưới gầm cánh tay robot.
2.  **Ánh sáng:** Đảm bảo đèn chiếu sáng từ trên xuống đều, không bị sọc bóng râm.
3.  **Vật thể:** Chuẩn bị các khối gỗ/nhựa có màu sắc đậm, rực rỡ (Ví dụ: Khối vuông màu Đỏ tươi, màu Xanh dương đậm) để OpenCV dễ bắt màu.

## 3. Cài đặt Thư viện Python trên Raspberry Pi 4
Mở Terminal trên Raspberry Pi 4 và chạy các lệnh sau để cài đặt môi trường xử lý ảnh:

```bash
# Cập nhật hệ thống
sudo apt-get update && sudo apt-get upgrade -y

# Cài đặt thư viện OpenCV cho Python
sudo apt-get install python3-opencv -y

# Cài đặt thư viện Pyserial để giao tiếp với ESP32
pip3 install pyserial numpy
```

## 4. Nguyên lý Hoạt động
1. Camera chụp ảnh liên tục (30 FPS).
2. Pi 4 dùng OpenCV chuyển ảnh sang dải màu HSV và lọc riêng màu Đỏ.
3. Pi 4 tính toán xem tâm của khối màu Đỏ đang nằm ở tọa độ Pixel nào `(X_pixel, Y_pixel)`.
4. Dùng thuật toán ánh xạ (Mapping) chuyển tọa độ Pixel sang Góc xoay `(Base_Angle, Shoulder_Angle)`.
5. Pi 4 gửi một chuỗi văn bản qua USB xuống ESP32. Ví dụ: `<B:120,S:45,E:130,G:90>`
6. ESP32 bắt được chuỗi, tách số và dùng hàm Nội suy mượt mà di chuyển Servo đi gắp vật!
