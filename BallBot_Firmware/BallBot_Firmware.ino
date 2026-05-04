#include <Wire.h>
#include <WiFi.h>

// ---------------------------------------------------------
// 1. CẤU HÌNH WIFI & WEBSOCKET (Để kết nối với Web App)
// ---------------------------------------------------------
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// ---------------------------------------------------------
// 2. CẤU HÌNH PIN ĐỘNG CƠ BƯỚC (NEMA 17 + A4988)
// ---------------------------------------------------------
#define DIR1 12
#define STEP1 14
#define DIR2 27
#define STEP2 26
#define DIR3 25
#define STEP3 33

// ---------------------------------------------------------
// 3. BIẾN TOÀN CỤC CHO IMU (Góc nghiêng)
// ---------------------------------------------------------
float pitch = 0.0;
float roll = 0.0;
// (Cần thư viện MPU6050 thực tế như Adafruit_MPU6050 để đọc I2C, 
// ở đây mô phỏng các biến giữ giá trị đo được).

// ---------------------------------------------------------
// 4. BỘ ĐIỀU KHIỂN PID
// ---------------------------------------------------------
float Kp = 35.5, Ki = 0.25, Kd = 1.80; // Thông số có thể cập nhật từ Web App

float setpoint_pitch = 0.0;
float setpoint_roll = 0.0;

float error_pitch, last_error_pitch, integral_pitch, derivative_pitch;
float error_roll, last_error_roll, integral_roll, derivative_roll;

float output_X = 0; // Vận tốc cần bù theo trục X (tiến/lùi)
float output_Y = 0; // Vận tốc cần bù theo trục Y (trái/phải)
float output_W = 0; // Vận tốc xoay tròn (từ Joystick)

unsigned long lastTime = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin(); // Khởi tạo I2C cho MPU6050
  
  // Thiết lập chân motor
  pinMode(DIR1, OUTPUT); pinMode(STEP1, OUTPUT);
  pinMode(DIR2, OUTPUT); pinMode(STEP2, OUTPUT);
  pinMode(DIR3, OUTPUT); pinMode(STEP3, OUTPUT);

  // Kết nối WiFi (Tùy chọn)
  /*
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("WiFi connected");
  */
  
  // Khởi tạo MPU6050 ở đây...
  
  lastTime = millis();
}

void loop() {
  unsigned long now = millis();
  float dt = (now - lastTime) / 1000.0; // Tính theo giây
  if (dt <= 0.0) return;
  lastTime = now;

  // 1. ĐỌC CẢM BIẾN IMU
  readIMU(); 

  // 2. NHẬN DỮ LIỆU TỪ WEB APP (Qua WiFi/Bluetooth)
  // receiveDataFromWebApp(); // Lấy Kp, Ki, Kd mới hoặc joystick (setpoint)

  // 3. TÍNH TOÁN PID CHO 2 TRỤC (PITCH & ROLL)
  calculatePID(dt);

  // 4. GIẢI MÃ ĐỘNG HỌC CHO 3 BÁNH OMNI (Kinematics)
  calculateOmniWheels();

  // 5. PHÁT XUNG XUẤT RA MOTOR (Chạy ngầm bằng Timer Interrupt là tốt nhất)
  // Đoạn này thường dùng thư viện AccelStepper hoặc Timer để băm xung STEP
}

// ---------------------------------------------------------
// HÀM ĐỌC IMU (CẦN GẮN THƯ VIỆN MPU6050)
// ---------------------------------------------------------
void readIMU() {
  // Thay thế bằng hàm đọc MPU6050 thực tế (I2C)
  // Kết hợp filter (Complementary hoặc Kalman) để có pitch và roll chính xác.
  // pitch = ... 
  // roll = ...
}

// ---------------------------------------------------------
// HÀM TÍNH TOÁN PID
// ---------------------------------------------------------
void calculatePID(float dt) {
  // --- Trục Pitch (X) ---
  error_pitch = setpoint_pitch - pitch;
  integral_pitch += error_pitch * dt;
  derivative_pitch = (error_pitch - last_error_pitch) / dt;
  output_X = (Kp * error_pitch) + (Ki * integral_pitch) + (Kd * derivative_pitch);
  last_error_pitch = error_pitch;

  // --- Trục Roll (Y) ---
  error_roll = setpoint_roll - roll;
  integral_roll += error_roll * dt;
  derivative_roll = (error_roll - last_error_roll) / dt;
  output_Y = (Kp * error_roll) + (Ki * integral_roll) + (Kd * derivative_roll);
  last_error_roll = error_roll;
}

// ---------------------------------------------------------
// ĐỘNG HỌC 3 BÁNH OMNI (120 độ)
// Biến output_X, output_Y (từ PID) thành tốc độ từng bánh
// ---------------------------------------------------------
void calculateOmniWheels() {
  // Công thức biến đổi vector V(x,y) thành 3 vector vận tốc bánh xe
  // Bánh 1: góc 0 hoặc 60 độ tùy cách lắp
  // Bánh 2: góc 120 độ
  // Bánh 3: góc 240 độ
  
  // Công thức chuẩn (Mô hình 3 bánh 120 độ):
  float v1 = -0.5 * output_X + 0.866 * output_Y + output_W;
  float v2 = -0.5 * output_X - 0.866 * output_Y + output_W;
  float v3 = output_X + output_W;

  // Cài đặt hướng (DIR) và tốc độ (STEP) cho 3 động cơ
  setMotorVelocity(1, v1);
  setMotorVelocity(2, v2);
  setMotorVelocity(3, v3);
}

// ---------------------------------------------------------
// HÀM ĐIỀU KHIỂN XUNG MOTOR
// ---------------------------------------------------------
void setMotorVelocity(int motor, float velocity) {
  bool dir = (velocity > 0);
  float abs_vel = abs(velocity);

  if (motor == 1) {
    digitalWrite(DIR1, dir ? HIGH : LOW);
    // Code băm xung STEP1 tương ứng với abs_vel
  } else if (motor == 2) {
    digitalWrite(DIR2, dir ? HIGH : LOW);
    // Code băm xung STEP2 tương ứng với abs_vel
  } else if (motor == 3) {
    digitalWrite(DIR3, dir ? HIGH : LOW);
    // Code băm xung STEP3 tương ứng với abs_vel
  }
}
