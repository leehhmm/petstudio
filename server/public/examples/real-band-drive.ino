// 실물 펫 운전: 웨어러블 기기를 기울이면 펫 로봇이 움직여요
// 준비: 웨어러블 기기 보드에는 '웨어러블 기기 펌웨어', 펫 보드에는 이 코드 (툴바에서 REAL로 바꾸고 업로드)
// 웨어러블 기기와 펫의 키트 번호가 같아야 해요 (기본 1번. 다르면 Pet pet(LION, REAL, 번호);)
// 앞뒤로 기울이면 직진 · 후진, 좌우로 기울이면 그 방향으로 제자리 회전
Pet pet(LION, SIM);
unsigned long lastPrint = 0;

void setup() {
  Serial.begin(115200);
}

void loop() {
  if (band.connected()) {
    pet.drive(band.pitch(), band.roll());
  } else {
    pet.stop();   // 웨어러블 기기 신호가 끊기면 멈춰요 (안전)
  }

  // 0.5초마다 웨어러블 기기 값을 시리얼 모니터에 보여 줘요
  if (millis() - lastPrint > 500) {
    lastPrint = millis();
    Serial.print("웨어러블 기기 ");
    Serial.print(band.connected() ? "연결됨" : "기다리는 중");
    Serial.print("  앞뒤: ");
    Serial.print(band.pitch());
    Serial.print("  좌우: ");
    Serial.println(band.roll());
  }
  delay(20);
}
