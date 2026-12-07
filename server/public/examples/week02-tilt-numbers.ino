// 밴드 기울기 값을 시리얼 모니터와 그래프로 확인해요
Pet pet(MONKEY, SIM);

void setup() {
  Serial.begin(115200);
}

void loop() {
  int p = band.pitch();
  int r = band.roll();
  Serial.print("pitch: ");
  Serial.print(p);
  Serial.print("  roll: ");
  Serial.println(r);
  delay(300);
}
