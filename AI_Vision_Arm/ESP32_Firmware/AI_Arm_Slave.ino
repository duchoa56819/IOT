#include <ESP32Servo.h>

// ---------------------------------------------------------
// CẤU HÌNH CHÂN SERVO (ESP32)
// ---------------------------------------------------------
#define PIN_BASE     13 // Trục 1 (Đế xoay)
#define PIN_SHOULDER 12 // Trục 2 (Vai)
#define PIN_ELBOW    14 // Trục 3 (Khuỷu tay)
#define PIN_GRIPPER  27 // Trục 4 (Mũi kẹp)

Servo servoBase;
Servo servoShoulder;
Servo servoElbow;
Servo servoGripper;

int currentBase = 90;
int currentShoulder = 90;
int currentElbow = 90;
int currentGripper = 45;

// Biến lưu trữ chuỗi nhận được từ Serial
String inputString = "";
bool stringComplete = false;

void setup() {
  Serial.begin(115200);
  
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  
  servoBase.setPeriodHertz(50);
  servoShoulder.setPeriodHertz(50);
  servoElbow.setPeriodHertz(50);
  servoGripper.setPeriodHertz(50);

  servoBase.attach(PIN_BASE, 500, 2400);
  servoShoulder.attach(PIN_SHOULDER, 500, 2400);
  servoElbow.attach(PIN_ELBOW, 500, 2400);
  servoGripper.attach(PIN_GRIPPER, 500, 2400);

  smoothMove(90, 90, 90, 45, 20); // Về Home
  Serial.println("ESP32 AI Slave Ready.");
}

void loop() {
  // 1. ĐỌC DỮ LIỆU TỪ RASPBERRY PI 4 GỬI QUA SERIAL
  while (Serial.available()) {
    char inChar = (char)Serial.read();
    inputString += inChar;
    if (inChar == '\n') {
      stringComplete = true;
    }
  }

  // 2. XỬ LÝ LỆNH NẾU ĐÃ NHẬN ĐỦ 1 DÒNG
  if (stringComplete) {
    parseCommand(inputString);
    inputString = "";
    stringComplete = false;
  }
}

// ---------------------------------------------------------
// HÀM TÁCH CHUỖI VÀ CHẠY MOTOR
// Chuẩn định dạng từ Pi 4: <B:120,S:90,E:120,G:90>
// ---------------------------------------------------------
void parseCommand(String cmd) {
  cmd.trim();
  
  if (cmd.startsWith("<") && cmd.endsWith(">")) {
    // Xóa dấu < và >
    cmd = cmd.substring(1, cmd.length() - 1);
    
    int tBase = currentBase;
    int tShoulder = currentShoulder;
    int tElbow = currentElbow;
    int tGripper = currentGripper;

    // Tách các biến phân cách bằng dấu phẩy
    int commaIndex = 0;
    while (cmd.length() > 0) {
      commaIndex = cmd.indexOf(',');
      String token;
      if (commaIndex == -1) {
        token = cmd; // Phần tử cuối
        cmd = "";
      } else {
        token = cmd.substring(0, commaIndex);
        cmd = cmd.substring(commaIndex + 1);
      }
      
      // Phân tích token "B:120"
      if (token.startsWith("B:")) tBase = token.substring(2).toInt();
      if (token.startsWith("S:")) tShoulder = token.substring(2).toInt();
      if (token.startsWith("E:")) tElbow = token.substring(2).toInt();
      if (token.startsWith("G:")) tGripper = token.substring(2).toInt();
    }
    
    // Ràng buộc giá trị an toàn (Chống gãy khung)
    tBase = constrain(tBase, 0, 180);
    tShoulder = constrain(tShoulder, 30, 150); // Không cho gập quá sát
    tElbow = constrain(tElbow, 30, 150);
    tGripper = constrain(tGripper, 0, 180);

    // Di chuyển mượt tới mục tiêu
    smoothMove(tBase, tShoulder, tElbow, tGripper, 10);
    Serial.println("OK: Moved to target.");
  }
}

// ---------------------------------------------------------
// HÀM NỘI SUY DI CHUYỂN MƯỢT
// ---------------------------------------------------------
void smoothMove(int targetBase, int targetShoulder, int targetElbow, int targetGripper, int speedDelay) {
  int diffBase = abs(targetBase - currentBase);
  int diffShoulder = abs(targetShoulder - currentShoulder);
  int diffElbow = abs(targetElbow - currentElbow);
  int diffGripper = abs(targetGripper - currentGripper);
  
  int maxDiff = max(max(diffBase, diffShoulder), max(diffElbow, diffGripper));
  if (maxDiff == 0) return;

  for (int i = 0; i <= maxDiff; i++) {
    int tempBase = currentBase + (targetBase - currentBase) * i / maxDiff;
    int tempShoulder = currentShoulder + (targetShoulder - currentShoulder) * i / maxDiff;
    int tempElbow = currentElbow + (targetElbow - currentElbow) * i / maxDiff;
    int tempGripper = currentGripper + (targetGripper - currentGripper) * i / maxDiff;

    servoBase.write(tempBase);
    servoShoulder.write(tempShoulder);
    servoElbow.write(tempElbow);
    servoGripper.write(tempGripper);
    
    delay(speedDelay);
  }

  currentBase = targetBase;
  currentShoulder = targetShoulder;
  currentElbow = targetElbow;
  currentGripper = targetGripper;
}
