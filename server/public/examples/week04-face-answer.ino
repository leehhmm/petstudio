// 4주 · 로봇의 얼굴  [정답]
// 한의 쪽지 4장: "동물은 얼굴을 먼저 봐. 내가 만든 얼굴은 다 무서워했어. 네가 그려 줘."
// 배우는 것: 조건문 if / else 로 상황에 맞는 표정 고르기
// 할 일: [표정 만들기] 탭에서 내 동물 표정을 그려 저장하고, 그 이름을 빈칸에 써도 돼요
// 지난주까지 만든 기능은 그대로 들어 있어요. 이번 주에 새로 생긴 부분은 "===== 4주" 아래에 있어요
Pet pet(LION, SIM);

void setup() {
  Serial.begin(115200);
}

// ===== 2주 · 운전: 장치를 기울이면 움직여요 =====
void driveByBand() {
  int p = band.pitch();   // 앞뒤 기울기 (앞으로 숙이면 +)
  int r = band.roll();    // 좌우 기울기 (오른쪽 +)
  if (p > 20) {
    pet.move(180, 180);
  }
  else if (p < -20) {
    pet.move(-150, -150);
  }
  else if (r > 20) {
    pet.move(140, -140);
  }
  else if (r < -20) {
    pet.move(-140, 140);
  }
  else {
    pet.stop();
  }
}

// ===== 4주 · 표정: 상황에 맞는 얼굴 =====
void faceByMove() {
  int p = band.pitch();
  int r = band.roll();
  // ❓ 아주 세게 기울이면 깜짝 놀란 얼굴! 몇 도부터가 "세게"일까요?
  if (abs(p) > 40 || abs(r) > 40) {
    pet.face("surprised");
  }
  // ❓ 움직이고 있을 때는 어떤 표정이 좋을까요?
  else if (abs(p) > 20 || abs(r) > 20) {
    pet.face("happy");
  }
  // ❓ 가만히 있을 때는요?
  else {
    pet.face("normal");
  }
}

void loop() {
  driveByBand();
  faceByMove();
  delay(50);
}
