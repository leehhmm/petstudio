// 6주 · 손길을 느끼다  [정답]
// 한의 쪽지 6장: "겁먹은 동물은 세게 부딪혀 오고, 편해진 동물은 살짝 기대 와. 로봇이 그 차이를 알아야 해."
// 배우는 것: 값을 여러 단계로 나누기(else if) · 변수에 값을 모으기
// 할 일: [센서 그래프] 탭에서 살짝 / 보통 / 세게 눌렀을 때 숫자를 재서 관찰 일지에 적어요
// 지난주까지 만든 기능은 그대로 들어 있어요. 이번 주에 새로 생긴 부분은 "===== 6주" 아래에 있어요
Pet pet(LION, SIM);
int mood = 50;      // 6주: 로봇의 기분 (0 ~ 100)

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
  for (int i = 0; i < 3; i++) {
    pet.rightArm(170);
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
    myHello();
  }
}

// ===== 6주 · 손길: 세기에 따라 다르게, 기분 모으기 =====
// 눌렀으면 true, 안 눌렀으면 false 를 돌려줘요
bool feelTouch() {
  int f = pet.pressure();
  // ❓ 세 단계의 기준값을 내가 잰 숫자로 정해요. 큰 숫자부터 검사해요
  if (f > 2000) {          // 세게
    pet.face("surprised");
    pet.arms(40, 40);
    delay(300);
    pet.arms(0, 0);
  }
  else if (f > 800) {      // 보통
    pet.face("happy");
    mood = mood + 1;
  }
  else if (f > 100) {      // 살짝
    pet.face("love");
    pet.wag(1);
    // ❓ 살짝 기대면 기분이 얼마나 오를까요?
    mood = mood + 2;
  }
  else {
    return false;
  }
  // ❓ 기분이 얼마나 차면 만세를 할까요?
  if (mood > 80) {
    pet.raise();
    mood = 50;
  }
  return true;
}

void loop() {
  driveByBand();
  if (!feelTouch()) {
    faceByMove();
  }
  doCommand();
  delay(50);
}
