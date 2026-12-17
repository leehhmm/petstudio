// MPU6050 테스트: 손목 기울기를 숫자로 확인해요
// 웨어러블 기기를 블루투스로 연결하고 가상 실행 → 시리얼 모니터와 센서 그래프에서 확인
Pet pet(LION, SIM);

void loop() {
  Serial.print("앞뒤(pitch): ");
  Serial.print(band.pitch());
  Serial.print("   좌우(roll): ");
  Serial.println(band.roll());
  pet.drive(band.pitch(), band.roll());
  delay(200);
}
