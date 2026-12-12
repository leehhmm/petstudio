// 7주 · 로봇의 눈  [정답]
// 한의 쪽지 7장: "네 신호를 로봇이 알아볼 수 있게 카드를 만들어 뒀어."
// 배우는 것: 카드 번호를 == 로 비교하기 · 카메라가 알아보는 거리와 각도
// 할 일: 카드를 0번부터 12번까지 순서대로 허스키렌즈에 학습시키고, 가까이 · 멀리 · 비스듬히 보여 주며 반응 표를 채워요
// 지난주까지 만든 기능은 그대로 들어 있어요. 이번 주에 새로 생긴 부분은 "===== 7주" 아래에 있어요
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
    mood = mood + 2;
  }
  else {
    return false;
  }
  if (mood > 80) {
    pet.raise();
    mood = 50;
  }
  return true;
}

// ===== 7주 · 카드: 보여 준 카드에 반응해요 =====
void handleCard(int id) {
  if (id == CARD_HAPPY) pet.face("happy");
  if (id == CARD_SAD) pet.face("sad");
  // ❓ 놀란 얼굴 카드(2번)를 보면 어떤 표정을 할까요?
  if (id == CARD_SURPRISED) pet.face("surprised");
  // ❓ 3번 카드의 이름은 무엇일까요? [카드] 탭에서 찾아봐요
  if (id == CARD_SLEEPY) pet.face("sleepy");
  if (id == CARD_LOVE) pet.face("love");
  // ❓ 화난 얼굴 카드(5번)도 직접 이어 봐요
  if (id == CARD_ANGRY) pet.face("angry");
  if (id >= 0 && id <= 5) delay(1500);     // 표정을 잠깐 보여 줘요
}

void loop() {
  driveByBand();
  if (!feelTouch()) {
    faceByMove();
  }
  doCommand();
  int id = pet.card();
  if (id >= 0) handleCard(id);
  delay(50);
}
