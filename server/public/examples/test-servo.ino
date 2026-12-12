// 서보 테스트: 왼팔 · 오른팔 · 꼬리를 차례로 움직여요
// 연결: 왼팔 신호선(주황) → 14번, 오른팔 → 25번, 꼬리 → 13번 / 빨강 → 5V, 갈색 → GND
// 실물: 툴바에서 REAL로 바꾸고 업로드 → 시리얼에 지금 움직이는 부위가 나와요
// 팔이 반대로 움직이면 DoroPet.h의 PET_ARM_L_REVERSE / PET_ARM_R_REVERSE를 0↔1로 바꿔요
Pet pet(LION, SIM);

void setup() {
  Serial.begin(115200);
}

void loop() {
  Serial.println("왼팔 올리기");
  pet.leftArm(180);
  delay(1000);
  pet.leftArm(0);
  delay(800);

  Serial.println("오른팔 올리기");
  pet.rightArm(180);
  delay(1000);
  pet.rightArm(0);
  delay(800);

  Serial.println("꼬리 흔들기");
  pet.wag(4);
  delay(800);

  Serial.println("만세!");
  pet.raise();
  delay(2000);
}
