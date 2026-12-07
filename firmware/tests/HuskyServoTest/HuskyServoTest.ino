// HuskyLens + 서보 1개 테스트 (DORO 보드 / ESP32)
// 서보 1개: 평소 90도, HuskyLens가 ID1을 보면 0도, ID2를 보면 180도
// 아무것도 못 알아보면(ID0) 다시 90도로 돌아와요.
//
// 연결 (핀은 아래 HL_RX_PIN, HL_TX_PIN에서 바꿀 수 있어요. ESP32는 UART를 아무 핀에나 연결할 수 있어요)
//   HuskyLens  T(초록) -> RX2 패드(IO16)  R(파랑) -> TX2 패드(IO17)  -(검정) -> GND  +(빨강) -> 5V
//   서보 SG90  주황(신호) -> IO25  빨강 -> 5V          갈색 -> GND
// HuskyLens 설정: General Settings > Protocol Type = UART 9600

#include <HUSKYLENS.h>

// ---- 1. 인식 모드: 둘 중 하나만 남기고 나머지 줄 앞에 // 붙이기 ----
#define MODE ALGORITHM_OBJECT_CLASSIFICATION   // 사물 분류 (바나나 모형 등 직접 학습)
// #define MODE ALGORITHM_TAG_RECOGNITION      // 태그(문양 카드)

// ---- 2. 핀 ----
const int HL_RX_PIN = 16;  // UART2 패드 RX2 <- HuskyLens T (19번 헤더 핀을 써도 돼요)
const int HL_TX_PIN = 17;  // UART2 패드 TX2 -> HuskyLens R (23번 헤더 핀을 써도 돼요)

// ---- 3. 서보 각도 ----
const int SERVO_PIN = 25;
const int ANGLE_NONE = 90;   // 아무것도 못 알아봤을 때 (평소)
const int ANGLE_ID1 = 0;     // ID1을 봤을 때
const int ANGLE_ID2 = 180;   // ID2를 봤을 때

HUSKYLENS huskylens;
int shownId = -1;     // 지금 서보에 반영된 ID
int candidate = -1;   // 새로 들어온 ID
int sameCount = 0;    // 같은 ID가 몇 번 연속으로 나왔는지

// ESP32 보드 버전 2.x와 3.x 모두에서 동작하게 (PWM 함수 이름이 달라요)
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
void servoBegin() { ledcAttach(SERVO_PIN, 50, 14); }
void servoDuty(uint32_t d) { ledcWrite(SERVO_PIN, d); }
#else
const int SERVO_CH = 0;
void servoBegin() { ledcSetup(SERVO_CH, 50, 14); ledcAttachPin(SERVO_PIN, SERVO_CH); }
void servoDuty(uint32_t d) { ledcWrite(SERVO_CH, d); }
#endif

void servoWrite(int deg) {
  int us = map(constrain(deg, 0, 180), 0, 180, 500, 2400);
  servoDuty((uint32_t)us * 16383 / 20000);
}

// HuskyLens가 지금 보고 있는 ID (못 알아보면 0, 통신 실패면 -1)
int readId() {
  if (!huskylens.request()) return -1;
  while (huskylens.available()) {
    HUSKYLENSResult r = huskylens.read();
    if (r.ID > 0) return r.ID;
  }
  return 0;
}

void setup() {
  Serial.begin(115200);
  servoBegin();  // 서보: 50Hz
  servoWrite(ANGLE_NONE);

  Serial2.begin(9600, SERIAL_8N1, HL_RX_PIN, HL_TX_PIN);
  while (!huskylens.begin(Serial2)) {
    Serial.println("HuskyLens를 찾지 못했어요. 선 연결(T->IO19, R->IO23)과 Protocol(UART 9600)을 확인하세요.");
    delay(1000);
  }
  huskylens.writeAlgorithm(MODE);
  Serial.println("준비 완료! HuskyLens에 학습한 물체를 보여 주세요.");
}

void loop() {
  int id = readId();
  if (id < 0) {
    Serial.println("HuskyLens 응답 없음");
    delay(300);
    return;
  }

  // 같은 ID가 3번 연속 나올 때만 반영해서 서보가 떨리지 않게 해요
  if (id == candidate) sameCount++;
  else { candidate = id; sameCount = 1; }

  if (sameCount == 3 && id != shownId) {
    shownId = id;
    if (id == 1) servoWrite(ANGLE_ID1);
    else if (id == 2) servoWrite(ANGLE_ID2);
    else servoWrite(ANGLE_NONE);
    Serial.printf("ID %d -> 서보 %d도\n", id, id == 1 ? ANGLE_ID1 : id == 2 ? ANGLE_ID2 : ANGLE_NONE);
  }
  delay(60);
}
