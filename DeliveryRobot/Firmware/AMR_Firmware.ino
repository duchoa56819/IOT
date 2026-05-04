#include <SPI.h>
#include <MFRC522.h>
#include <WiFi.h>

// ---------------------------------------------------------
// 1. CẤU HÌNH WIFI & GIAO TIẾP (WebSockets / MQTT)
// ---------------------------------------------------------
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
String currentDestination = ""; // Lệnh đích đến từ Web App ("Desk A", "Base")

// ---------------------------------------------------------
// 2. CẤU HÌNH MẠCH RFID (RC522)
// ---------------------------------------------------------
#define RST_PIN         22
#define SS_PIN          21
MFRC522 mfrc522(SS_PIN, RST_PIN);

// Thẻ ID trạm dừng (Thay đổi theo UID thực tế của thẻ)
String tagBase = "DE AD BE EF";
String tagDeskA = "11 22 33 44";
String tagDeskB = "55 66 77 88";

// ---------------------------------------------------------
// 3. CẤU HÌNH CẢM BIẾN DÒ LINE (5 Mắt Hồng Ngoại)
// ---------------------------------------------------------
const int s1 = 34, s2 = 35, s3 = 32, s4 = 33, s5 = 25; // Chân Digital (0/1)

// ---------------------------------------------------------
// 4. CẤU HÌNH ĐỘNG CƠ (4 Bánh Mecanum - L298N)
// ---------------------------------------------------------
// Bánh Trái Trước (Front Left - FL)
#define IN1_FL 13
#define IN2_FL 12
#define EN_FL  14
// Bánh Phải Trước (Front Right - FR)
#define IN3_FR 27
#define IN4_FR 26
#define EN_FR  25
// Bánh Trái Sau (Back Left - BL)
#define IN1_BL 33 // Ví dụ
#define IN2_BL 32
#define EN_BL  15
// Bánh Phải Sau (Back Right - BR)
#define IN3_BR 4
#define IN4_BR 0
#define EN_BR  2

// ---------------------------------------------------------
// 5. PID LINE TRACKING
// ---------------------------------------------------------
float Kp = 15.0, Ki = 0.0, Kd = 5.0;
float error = 0, last_error = 0, P, I, D;
int base_speed = 150; // Tốc độ cơ bản (0 - 255)

void setup() {
  Serial.begin(115200);
  
  // Khởi tạo SPI và RFID
  SPI.begin();
  mfrc522.PCD_Init();
  
  // Khởi tạo cảm biến dò Line
  pinMode(s1, INPUT); pinMode(s2, INPUT); pinMode(s3, INPUT);
  pinMode(s4, INPUT); pinMode(s5, INPUT);

  // Khởi tạo Motor
  pinMode(IN1_FL, OUTPUT); pinMode(IN2_FL, OUTPUT); pinMode(EN_FL, OUTPUT);
  // ... (Làm tương tự cho các bánh còn lại) ...

  Serial.println("AMR System Booted.");
}

void loop() {
  // 1. CHỜ LỆNH ĐIỀU PHỐI (Chỉ di chuyển nếu có lệnh)
  if (currentDestination == "") {
    stopMotors();
    // receiveCommandFromWeb(); // Kiểm tra lệnh mới từ WiFi
    return;
  }

  // 2. DÒ LINE & TÍNH TOÁN LỖI (PID Error)
  int lineError = readLineSensors();
  
  // 3. TÍNH TOÁN PID ĐỂ THEO VẠCH
  P = lineError;
  I = I + error;
  D = error - last_error;
  int PID_value = (Kp * P) + (Ki * I) + (Kd * D);
  last_error = error;

  // 4. KIỂM SOÁT ĐỘNG HỌC MECANUM ĐỂ DÒ ĐƯỜNG (Vi sai)
  // Bánh xe chạy thẳng, PID_value bù vận tốc 2 bên để ôm cua.
  int left_speed = base_speed + PID_value;
  int right_speed = base_speed - PID_value;
  driveMecanum(left_speed, right_speed, left_speed, right_speed); // Chạy tiến với độ xoay

  // 5. ĐỌC THẺ RFID ĐỂ BIẾT ĐẾN TRẠM CHƯA
  checkRFIDStop();
}

// ---------------------------------------------------------
// ĐỌC VỊ TRÍ VẠCH (Trả về lỗi từ -4 đến +4)
// ---------------------------------------------------------
int readLineSensors() {
  int l1 = digitalRead(s1);
  int l2 = digitalRead(s2);
  int l3 = digitalRead(s3);
  int l4 = digitalRead(s4);
  int l5 = digitalRead(s5);

  // Giả sử vạch đen = 1, nền trắng = 0
  if(l1==1 && l2==0 && l3==0 && l4==0 && l5==0) error = -4;
  else if(l1==1 && l2==1 && l3==0 && l4==0 && l5==0) error = -3;
  else if(l1==0 && l2==1 && l3==0 && l4==0 && l5==0) error = -2;
  else if(l1==0 && l2==1 && l3==1 && l4==0 && l5==0) error = -1;
  else if(l1==0 && l2==0 && l3==1 && l4==0 && l5==0) error = 0; // Đang ở giữa vạch
  else if(l1==0 && l2==0 && l3==1 && l4==1 && l5==0) error = 1;
  else if(l1==0 && l2==0 && l3==0 && l4==1 && l5==0) error = 2;
  else if(l1==0 && l2==0 && l3==0 && l4==1 && l5==1) error = 3;
  else if(l1==0 && l2==0 && l3==0 && l4==0 && l5==1) error = 4;
  return error;
}

// ---------------------------------------------------------
// ĐIỀU KHIỂN CƠ BẢN 4 BÁNH MECANUM
// ---------------------------------------------------------
void driveMecanum(int fl, int fr, int bl, int br) {
  // Ràng buộc giới hạn PWM (0-255)
  fl = constrain(fl, 0, 255);
  fr = constrain(fr, 0, 255);
  // ... Ghi Analog PWM cho chân EN_FL, EN_FR ...
  
  // (Trong thực tế, bạn sẽ cần hàm chuyển tốc độ âm thành số de lui)
  analogWrite(EN_FL, fl); digitalWrite(IN1_FL, HIGH); digitalWrite(IN2_FL, LOW);
  analogWrite(EN_FR, fr); digitalWrite(IN3_FR, HIGH); digitalWrite(IN4_FR, LOW);
  // Cài đặt cho bánh sau...
}

void stopMotors() {
  analogWrite(EN_FL, 0); analogWrite(EN_FR, 0);
}

// ---------------------------------------------------------
// ĐỌC THẺ RFID KIỂM TRA TRẠM
// ---------------------------------------------------------
void checkRFIDStop() {
  if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) return;

  String content = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
     content.concat(String(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " "));
     content.concat(String(mfrc522.uid.uidByte[i], HEX));
  }
  content.toUpperCase();
  String currentTag = content.substring(1);

  // Nếu thẻ vừa đọc trùng với điểm cần đến -> Dừng lại
  if (currentDestination == "Base" && currentTag == tagBase) {
    stopMotors();
    currentDestination = ""; // Đã hoàn thành
    Serial.println("Arrived at Base");
  } 
  else if (currentDestination == "Desk A" && currentTag == tagDeskA) {
    stopMotors();
    currentDestination = ""; // Đã hoàn thành
    Serial.println("Arrived at Desk A");
  }
  
  delay(1000); // Tránh đọc liên tục 1 thẻ
}
