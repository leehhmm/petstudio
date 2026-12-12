// 8주 · 첫 출동  [정답]
// 한의 쪽지 8장: "준비됐으면 오늘 밤 보내."  → [CCTV 기록실]이 처음 열려요
// 배우는 것: 그리고(&&) · 아니면(!) · 운전 모드와 카드 모드 나누기
// 할 일: 외형을 씌운 뒤 ☾ 밤 실전으로 바꿔 [오늘 밤 보내기]
// 지난주까지 만든 기능은 그대로 들어 있어요. 이번 주에 새로 생긴 부분은 "===== 8주" 아래에 있어요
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
  if (id == CARD_SURPRISED) pet.face("surprised");
  if (id == CARD_SLEEPY) pet.face("sleepy");
  if (id == CARD_LOVE) pet.face("love");
  if (id == CARD_ANGRY) pet.face("angry");
  if (id >= 0 && id <= 5) delay(1500);     // 표정을 잠깐 보여 줘요
}

void loop() {
  // 운전 모드: 장치가 연결돼 있고, 그리고 카드함이 닫혀 있을 때
  // ❓ "그리고"를 코드로는 어떻게 쓸까요?
  if (band.connected() && !band.lidOpen()) {
    driveByBand();
    if (!feelTouch()) {
      faceByMove();
    }
  }
  // 카드 모드: 카드함을 열었거나 신호가 끊기면
  else {
    // ❓ 카드를 보여 주는 동안 로봇은 무엇을 해야 할까요?
    pet.stop();
    int id = pet.card();
    if (id >= 0) handleCard(id);
  }
  doCommand();
  delay(50);
}
