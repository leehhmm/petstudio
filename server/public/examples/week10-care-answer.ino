// 10주 · 말 가르치기 ②  [정답]
// CCTV: 동물이 로봇 옆에 잠깐 멈춰 섰다. 이제 먹이고, 기다리고, 안심시켜요
// 배우는 것: 반복(for)으로 되풀이하기 · delay로 기다리는 시간 정하기
// 먹이 = 쪼아 먹는 시늉 · 기다려 = 양팔을 번갈아 천천히 · 괜찮아 = 멈추고 눈만 천천히 깜빡
// 지난주까지 만든 기능은 그대로 들어 있어요. 이번 주에 새로 생긴 부분은 "===== 10주" 아래에 있어요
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

// ===== 9주 · 말 카드 ①: 안녕 · 반가워 · 놀자 · 신난다 =====
void sayHello() {          // 안녕: 한 팔로 인사
  pet.face("happy");
  pet.wave(2);
  pet.face("normal");
}
void sayWelcome() {        // 반가워: 두 팔 번쩍
  pet.face("love");
  pet.raise();
  pet.face("normal");
}
void sayPlay() {           // 놀자: 꼬리 신나게
  pet.face("happy");
  pet.wag(5);
  pet.face("normal");
}
void sayExcited() {        // 신난다
  pet.face("happy");
  pet.spin();
  pet.flap(3);
  pet.face("normal");
}

// ===== 10주 · 말 카드 ②: 먹이 · 기다려 · 괜찮아 =====
void showFood() {          // 먹이: 쪼아 먹는 시늉
  pet.face("happy");
  // ❓ 몇 번 쪼아 먹는 시늉을 할까요?
  for (int i = 0; i < 3; i++) {
    pet.forward(150);
    pet.backward(150);
  }
  pet.face("normal");
}
void showWait() {          // 기다려: 양팔을 번갈아 천천히
  pet.stop();
  for (int i = 0; i < 2; i++) {
    pet.leftArm(60);
    // ❓ 천천히 보여 주려면 얼마나 기다릴까요?
    delay(600);
    pet.leftArm(0);
    pet.rightArm(60);
    delay(600);
    pet.rightArm(0);
  }
}
void showOkay() {          // 괜찮아: 멈추고 눈만 천천히 깜빡
  pet.stop();
  // ❓ 눈을 몇 번 깜빡일까요? 아주 천천히 해야 동물이 안심해요
  for (int i = 0; i < 3; i++) {
    // ❓ 눈 감은 표정의 이름은?
    pet.face("blink");
    delay(800);
    pet.face("normal");
    delay(800);
  }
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
  if (id == CARD_HELLO) sayHello();
  if (id == CARD_WELCOME) sayWelcome();
  if (id == CARD_PLAY) sayPlay();
  if (id == CARD_EXCITED) sayExcited();
  if (id == CARD_FOOD) showFood();
  if (id == CARD_WAIT) showWait();
  if (id == CARD_OKAY) showOkay();
}

void loop() {
  // 운전 모드: 장치가 연결돼 있고, 그리고 카드함이 닫혀 있을 때
  if (band.connected() && !band.lidOpen()) {
    driveByBand();
    if (!feelTouch()) {
      faceByMove();
    }
  }
  // 카드 모드: 카드함을 열었거나 신호가 끊기면
  else {
    pet.stop();
    int id = pet.card();
    if (id >= 0) handleCard(id);
  }
  doCommand();
  delay(50);
}
