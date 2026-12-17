// 웨어러블 기기 테스트: 기울기 센서 MPU6050 (SDA 19, SCL 23)
// 웨어러블 기기 보드에 올리는 코드예요 (펫 X). 올린 뒤 [시리얼 모니터]를 115200으로 열어요
// 앞으로 숙이면 앞뒤 값이 +, 오른쪽으로 기울이면 좌우 값이 + 가 되면 정상이에요
#include <Wire.h>

#define PIN_SDA 19
#define PIN_SCL 23

void setup() {
  Serial.begin(115200);
  Wire1.begin(PIN_SDA, PIN_SCL);
  Wire1.beginTransmission(0x68);
  Wire1.write(0x6B);
  Wire1.write(0);                  // MPU6050 깨우기
  if (Wire1.endTransmission() == 0) {
    Serial.println("MPU6050 찾았어요!");
  } else {
    Serial.println("MPU6050을 못 찾았어요. SDA 19, SCL 23, VCC, GND 연결을 확인하세요.");
  }
}

void loop() {
  Wire1.beginTransmission(0x68);
  Wire1.write(0x3B);
  Wire1.endTransmission(false);
  Wire1.requestFrom(0x68, 6);
  int16_t ax = (Wire1.read() << 8) | Wire1.read();
  int16_t ay = (Wire1.read() << 8) | Wire1.read();
  int16_t az = (Wire1.read() << 8) | Wire1.read();
  // 우리 웨어러블 기기는 센서가 뒤집혀 달려 있어서 앞뒤에 - 를 붙여요 (펌웨어의 PITCH_SIGN -1 과 같아요)
  float pitch = -atan2((float)ax, sqrt((float)ay * ay + (float)az * az)) * 57.2958;
  float roll = atan2((float)ay, (float)az) * 57.2958;
  Serial.print("앞뒤 ");
  Serial.print((int)pitch);
  Serial.print("   좌우 ");
  Serial.println((int)roll);
  delay(200);
}
