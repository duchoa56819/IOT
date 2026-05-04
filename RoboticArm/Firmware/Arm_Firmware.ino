#include <ESP32Servo.h>
#include <WiFi.h>

// ---------------------------------------------------------
// 1. CẤU HÌNH WIFI & WEBSOCKET
// ---------------------------------------------------------
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// ---------------------------------------------------------
// 2. CẤU HÌNH CHÂN SERVO (ESP32)
// ---------------------------------------------------------
#define PIN_BASE     13 // Trục 1 (Đế xoay)
#define PIN_SHOULDER 12 // Trục 2 (Vai)
#define PIN_ELBOW    14 // Trục 3 (Khuỷu tay)
#define PIN_GRIPPER  27 // Trục 4 (Mũi kẹp)

Servo servoBase;
Servo servoShoulder;
Servo servoElbow;
Servo servoGripper;

// Góc hiện tại của các khớp
int currentBase = 90;
int currentShoulder = 90;
int currentElbow = 90;
int currentGripper = 45;

// ---------------------------------------------------------
// 3. BỘ NHỚ LƯU TRỮ CHUỖI HÀNH ĐỘNG (Sequence Memory)
// ---------------------------------------------------------
#define MAX_STEPS 50
int sequence[MAX_STEPS][4]; // Mảng 2 chiều lưu [Step][4 Góc]
int stepCount = 0;
bool isPlaying = false;
int currentStepPlaying = 0;

void setup() {
  Serial.begin(115200);

  // Cấu hình PWM cho Servo ESP32 (Chuẩn 50Hz)
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  
  servoBase.setPeriodHertz(50);
  servoShoulder.setPeriodHertz(50);
  servoElbow.setPeriodHertz(50);
  servoGripper.setPeriodHertz(50);

  // Gắn chân điều khiển
  servoBase.attach(PIN_BASE, 500, 2400);
  servoShoulder.attach(PIN_SHOULDER, 500, 2400);
  servoElbow.attach(PIN_ELBOW, 500, 2400);
  servoGripper.attach(PIN_GRIPPER, 500, 2400);

  // Đưa về Home Position
  moveToHome();
  
  Serial.println("Robotic Arm Initialized. Ready for commands.");
}

void loop() {
  // 1. Xử lý nhận lệnh từ Web (Ví dụ: Web gửi JSON chứa mảng góc)
  // receiveCommandsFromWeb();

  // 2. Chạy chuỗi hành động nếu đang ở chế độ Play
  if (isPlaying && stepCount > 0) {
    playSequence();
  }
}

// ---------------------------------------------------------
// HÀM NỘI SUY DI CHUYỂN MƯỢT (Interpolation)
// Cực kỳ quan trọng để robot không bị giật đùng đùng
// ---------------------------------------------------------
void smoothMove(int targetBase, int targetShoulder, int targetElbow, int targetGripper, int speedDelay = 15) {
  // Tìm chênh lệch góc lớn nhất trong 4 trục để tính số bước lặp
  int diffBase = abs(targetBase - currentBase);
  int diffShoulder = abs(targetShoulder - currentShoulder);
  int diffElbow = abs(targetElbow - currentElbow);
  int diffGripper = abs(targetGripper - currentGripper);
  
  int maxDiff = max(max(diffBase, diffShoulder), max(diffElbow, diffGripper));

  if (maxDiff == 0) return;

  // Di chuyển nhích từng độ một
  for (int i = 0; i <= maxDiff; i++) {
    // Map i (0->maxDiff) sang khoảng (current->target)
    int tempBase = currentBase + (targetBase - currentBase) * i / maxDiff;
    int tempShoulder = currentShoulder + (targetShoulder - currentShoulder) * i / maxDiff;
    int tempElbow = currentElbow + (targetElbow - currentElbow) * i / maxDiff;
    int tempGripper = currentGripper + (targetGripper - currentGripper) * i / maxDiff;

    servoBase.write(tempBase);
    servoShoulder.write(tempShoulder);
    servoElbow.write(tempElbow);
    servoGripper.write(tempGripper);
    
    delay(speedDelay); // Điều chỉnh tốc độ di chuyển tổng thể
  }

  // Cập nhật góc hiện tại
  currentBase = targetBase;
  currentShoulder = targetShoulder;
  currentElbow = targetElbow;
  currentGripper = targetGripper;
}

// ---------------------------------------------------------
// QUẢN LÝ CHUỖI HÀNH ĐỘNG
// ---------------------------------------------------------
void recordStep(int b, int s, int e, int g) {
  if (stepCount < MAX_STEPS) {
    sequence[stepCount][0] = b;
    sequence[stepCount][1] = s;
    sequence[stepCount][2] = e;
    sequence[stepCount][3] = g;
    stepCount++;
    Serial.println("Step Recorded.");
  } else {
    Serial.println("Memory Full!");
  }
}

void playSequence() {
  if (currentStepPlaying >= stepCount) {
    // Chạy xong chuỗi
    isPlaying = false;
    currentStepPlaying = 0;
    Serial.println("Sequence Finished.");
    return;
  }

  int targetB = sequence[currentStepPlaying][0];
  int targetS = sequence[currentStepPlaying][1];
  int targetE = sequence[currentStepPlaying][2];
  int targetG = sequence[currentStepPlaying][3];

  Serial.print("Playing Step: "); Serial.println(currentStepPlaying);
  
  // Di chuyển mượt đến điểm mục tiêu trong mảng
  smoothMove(targetB, targetS, targetE, targetG, 15);
  
  delay(500); // Dừng 0.5s ở mỗi trạm để thả gắp ổn định
  currentStepPlaying++;
}

void moveToHome() {
  smoothMove(90, 90, 90, 45, 20); // Đi chậm về Home
}
