// 5주 · 로봇의 팔과 꼬리  [정답]
// 한의 쪽지 5장: "말은 동물에게 안 통해. 몸으로 보여 줘야 해."
// 배우는 것: 순서대로 움직이기 · delay로 시간 주기 · 반복(for) · 내 함수 만들기
// 할 일: 오른쪽 [만세] [인사] 버튼으로 로봇에게 명령을 보내요
// 지난주까지 만든 기능은 그대로 들어 있어요. 이번 주에 새로 생긴 부분은 "===== 5주" 아래에 있어요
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
  if (abs(p) > 40 || abs(r) > 40) {
    pet.face("surprised");
  }
  else if (abs(p) > 20 || abs(r) > 20) {
    pet.face("happy");
  }
  else {
    pet.face("normal");
  }
}

// ===== 5주 · 몸짓: 나만의 인사 =====
void myHello() {
  pet.face("love");
  // ❓ 팔을 몇 번 흔들까요?
  for (int i = 0; i < 3; i++) {
    // ❓ 팔을 몇 도까지 들까요? (0 = 내림, 180 = 끝까지)
    pet.rightArm(170);
    // ❓ 얼마나 빨리 흔들까요? 숫자가 작을수록 빨라요
    delay(250);
    pet.rightArm(110);
    delay(250);
  }
  pet.rightArm(0);
  pet.wag(2);
  pet.face("normal");
}

// 앱의 [만세] [인사] 버튼
void doCommand() {
  int cmd = pet.command();
  if (cmd == CMD_RAISE) {
    pet.raise();
  }
  if (cmd == CMD_HELLO) {
    // ❓ 인사 버튼을 누르면 어떤 함수를 부를까요?
    myHello();
  }
}

void loop() {
  driveByBand();
  faceByMove();
  doCommand();
  delay(50);
}
