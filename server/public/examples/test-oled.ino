// OLED 표정 테스트: 펫 표정 7가지를 2초씩 차례로 보여 줘요
// 실물: OLED를 보드의 OLED PIN 헤더(GND, VCC/3V3, SCL, SDA)에 연결 → REAL로 바꿔 업로드
// 가상: 가상 실행하면 화면 속 펫 얼굴이 같은 순서로 바뀌어요
Pet pet(PENGUIN, SIM);

void setup() {
  Serial.begin(115200);
  pet.name("표정 테스트");   // 처음 2.5초는 이름이 보여요
  delay(2500);
}

void showFace(const char* f) {
  Serial.print("표정: ");
  Serial.println(f);
  pet.face(f);
  delay(2000);
}

void loop() {
  showFace("normal");     // 기본
  showFace("happy");      // 기쁨
  showFace("sad");        // 슬픔
  showFace("surprised");  // 놀람
  showFace("sleepy");     // 졸림
  showFace("love");       // 하트 눈
  showFace("angry");      // 화남
}
