// 내 펫에게 이름을 지어 주고 인사해요
Pet pet(PENGUIN, SIM);

void setup() {
  Serial.begin(115200);
  pet.face("surprised");
  delay(1000);
  pet.adopt();
  Serial.println("이름을 지어 줬어요!");
  pet.hello();
}

void loop() {
  pet.face("happy");
  delay(2000);
  pet.face("sleepy");
  delay(2000);
}
