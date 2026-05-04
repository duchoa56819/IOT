#include <ros.h>
#include <geometry_msgs/Twist.h>
#include <std_msgs/Float32.h>

ros::NodeHandle nh;

// ---------------------------------------------------------
// 1. CẤU HÌNH ĐỘNG CƠ (Ví dụ 2 bánh cho dễ hiểu - Differential Drive)
// Nếu dùng Mecanum thì khai báo 4 bánh tương tự dự án trước
// ---------------------------------------------------------
#define IN1_L 12
#define IN2_L 13
#define EN_L  14

#define IN3_R 26
#define IN4_R 27
#define EN_R  25

// ---------------------------------------------------------
// 2. CẤU HÌNH ENCODER (Để tính Odometry cho ROS)
// ---------------------------------------------------------
#define ENC_L_A 34
#define ENC_L_B 35
#define ENC_R_A 32
#define ENC_R_B 33

volatile long encoderLeftCount = 0;
volatile long encoderRightCount = 0;

// Ngắt (Interrupt) để đếm xung Encoder
void IRAM_ATTR leftEncoderISR() {
  if (digitalRead(ENC_L_A) == digitalRead(ENC_L_B)) {
    encoderLeftCount++;
  } else {
    encoderLeftCount--;
  }
}

void IRAM_ATTR rightEncoderISR() {
  if (digitalRead(ENC_R_A) == digitalRead(ENC_R_B)) {
    encoderRightCount++;
  } else {
    encoderRightCount--;
  }
}

// ---------------------------------------------------------
// 3. ROS CALLBACK: Nhận lệnh vận tốc từ Raspberry Pi (cmd_vel)
// ---------------------------------------------------------
float linear_x = 0;
float angular_z = 0;

void cmdVelCallback(const geometry_msgs::Twist& msg) {
  linear_x = msg.linear.x;   // Vận tốc tiến/lùi (m/s)
  angular_z = msg.angular.z; // Vận tốc xoay (rad/s)
  
  // Chuyển đổi vận tốc ROS (Twist) sang tốc độ từng bánh (Kinematics)
  // v_left = linear_x - (angular_z * wheel_base_width / 2)
  // v_right = linear_x + (angular_z * wheel_base_width / 2)
  
  float v_left = linear_x - (angular_z * 0.15); // Giả sử khoảng cách 2 bánh là 30cm (0.3m)
  float v_right = linear_x + (angular_z * 0.15);
  
  // Gọi hàm điều khiển motor (Cần scale v_left/v_right ra dải PWM 0-255 bằng PID)
  driveMotors(v_left, v_right);
}

ros::Subscriber<geometry_msgs::Twist> subCmdVel("cmd_vel", &cmdVelCallback);

// Publisher gửi dữ liệu Encoder (Ticks) lên cho Raspberry Pi tính Odometry
std_msgs::Float32 left_ticks_msg;
std_msgs::Float32 right_ticks_msg;
ros::Publisher pubLeftTicks("lwheel_ticks", &left_ticks_msg);
ros::Publisher pubRightTicks("rwheel_ticks", &right_ticks_msg);

void setup() {
  // Khởi tạo Serial cho rosserial
  nh.getHardware()->setBaud(115200);
  nh.initNode();
  
  nh.subscribe(subCmdVel);
  nh.advertise(pubLeftTicks);
  nh.advertise(pubRightTicks);

  // Khởi tạo chân Motor
  pinMode(IN1_L, OUTPUT); pinMode(IN2_L, OUTPUT); pinMode(EN_L, OUTPUT);
  pinMode(IN3_R, OUTPUT); pinMode(IN4_R, OUTPUT); pinMode(EN_R, OUTPUT);

  // Khởi tạo ngắt Encoder
  pinMode(ENC_L_A, INPUT_PULLUP); pinMode(ENC_L_B, INPUT_PULLUP);
  pinMode(ENC_R_A, INPUT_PULLUP); pinMode(ENC_R_B, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(ENC_L_A), leftEncoderISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC_R_A), rightEncoderISR, CHANGE);
}

void loop() {
  // Xuất dữ liệu Encoder lên Pi mỗi 50ms (20Hz)
  static unsigned long lastTime = 0;
  if (millis() - lastTime >= 50) {
    left_ticks_msg.data = encoderLeftCount;
    right_ticks_msg.data = encoderRightCount;
    pubLeftTicks.publish(&left_ticks_msg);
    pubRightTicks.publish(&right_ticks_msg);
    lastTime = millis();
  }

  nh.spinOnce();
  delay(1);
}

// ---------------------------------------------------------
// HÀM ĐIỀU KHIỂN MOTOR ĐƠN GIẢN
// (Thực tế bạn cần dùng bộ điều khiển PID vận tốc ở đây)
// ---------------------------------------------------------
void driveMotors(float v_l, float v_r) {
  // Scale vận tốc m/s ra PWM (0-255). 
  // Code mẫu chỉ mang tính minh họa hướng chạy.
  int pwm_l = constrain(abs(v_l) * 500, 0, 255); 
  int pwm_r = constrain(abs(v_r) * 500, 0, 255);

  // Bánh trái
  if (v_l > 0) {
    digitalWrite(IN1_L, HIGH); digitalWrite(IN2_L, LOW);
  } else {
    digitalWrite(IN1_L, LOW); digitalWrite(IN2_L, HIGH);
  }
  analogWrite(EN_L, pwm_l);

  // Bánh phải
  if (v_r > 0) {
    digitalWrite(IN3_R, HIGH); digitalWrite(IN4_R, LOW);
  } else {
    digitalWrite(IN3_R, LOW); digitalWrite(IN4_R, HIGH);
  }
  analogWrite(EN_R, pwm_r);
}
