// 12주 · 최종 발표: 모든 기능 완성본 (시연용)
// 그동안 만든 것을 하나로 합친 완성본이에요
// 결석했거나 처음부터 다시 할 때 올려요
// ▶ 먼저 ☀ 낮 연습 → [▶ 가상 실행]
//   그다음 ☾ 밤 실전 → [로봇에 올리기]

Pet pet(LION, SIM);

// ===== 내가 정한 값 (공작소가 기억해요) =====
int FRONT_ANGLE = 20;   // 2주: 앞으로 가는 기울기 · 앞 주에 정한 값
int BACK_ANGLE = 20;   // 2주: 뒤로 가는 기울기 · 앞 주에 정한 값
int TURN_ANGLE = 20;   // 2주: 도는 기울기 · 앞 주에 정한 값
int GO_SPEED = 180;   // 3주: 앞으로 가는 세기 · 앞 주에 정한 값
int BACK_SPEED = 230;   // 4주: 바닥에서 뒤로 가는 세기 · 앞 주에 정한 값
int TURN_SPEED = 200;   // 4주: 바닥에서 도는 세기 · 앞 주에 정한 값
int STRONG_TILT = 40;   // 5주: 놀라는 기울기 · 앞 주에 정한 값
int ARM_UP = 150;   // 6주: 팔 올리는 각도 · 앞 주에 정한 값
int ARM_DOWN = 90;   // 6주: 팔 내리는 각도 · 앞 주에 정한 값
int WAVE_TIME = 250;   // 6주: 한 번 흔드는 시간 · 앞 주에 정한 값
int SOFT_PRESS = 300;   // 7주: 살짝 만진 압력 · 앞 주에 정한 값
int HARD_PRESS = 3000;   // 7주: 세게 누른 압력 · 앞 주에 정한 값

// ----- 운전 (2주·4주에 만든 것) -----
void driveByBand() {
  int p = band.pitch();   // 앞뒤 기울기 (앞 +, 뒤 -)
  int r = band.roll();    // 좌우 기울기 (오른쪽 +, 왼쪽 -)
  if (p > FRONT_ANGLE) pet.move(GO_SPEED, GO_SPEED);
  else if (p < -BACK_ANGLE) pet.move(-BACK_SPEED, -BACK_SPEED);
  else if (r > TURN_ANGLE) pet.move(TURN_SPEED, -TURN_SPEED);
  else if (r < -TURN_ANGLE) pet.move(-TURN_SPEED, TURN_SPEED);
  else pet.stop();
}

// ----- 5주: 상황에 맞는 표정 -----
void faceByMove() {
  int p = band.pitch();
  int r = band.roll();
  if (abs(p) > STRONG_TILT || abs(r) > STRONG_TILT) pet.face("surprised");
  else if (abs(p) > FRONT_ANGLE || abs(r) > TURN_ANGLE) pet.face("happy");
  else pet.face("normal");
}

// ----- 6주에 만든 손 흔들기 (기억나죠?) -----
void myWave(int times) {
  for (int i = 0; i < times; i++) {
    pet.rightArm(ARM_UP);   delay(WAVE_TIME);
    pet.rightArm(ARM_DOWN); delay(WAVE_TIME);
  }
  pet.rightArm(0);
}

// ----- 10주: 인사 카드 -----
void sayHello() { pet.face("happy"); myWave(2); pet.face("normal"); }
void sayWelcome() {
  pet.face("love");
  for (int i = 0; i < 2; i++) { pet.arms(ARM_UP, ARM_UP); delay(WAVE_TIME); pet.arms(0, 0); delay(WAVE_TIME); }
  pet.face("normal");
}
void sayPlay() {
  pet.face("happy"); pet.move(150, -150);
  for (int i = 0; i < 3; i++) { pet.tail(60); delay(150); pet.tail(120); delay(150); }
  pet.stop(); pet.tail(90); pet.face("normal");
}
void sayExcited() { pet.face("love"); myWave(3); pet.face("normal"); }

// ----- 11주: 돌봄 카드와 나만의 카드 -----
void sayFood() { pet.face("happy"); pet.arms(90, 90); delay(1500); pet.arms(0, 0); pet.face("normal"); }
void sayWait() { pet.stop(); pet.face("sleepy"); delay(3000); pet.face("normal"); }
void sayOkay() {
  pet.face("love");
  for (int i = 0; i < 3; i++) { pet.tail(70); delay(400); pet.tail(110); delay(400); }
  pet.tail(90); pet.face("normal");
}
void myCard() { pet.face("love"); myWave(2); }   // 14번: 나만의 행동으로 바꿔요

// ----- 7주: 손길에 반응하기 (쓰다듬기) -----
void touchReact(int v) {
  if (v > HARD_PRESS) {                 // 세게 누르면: 깜짝 놀라 두 팔 번쩍 + 도리도리
    pet.face("surprised");
    pet.addMood(-2);
    pet.arms(160, 160);                 // 놀라서 두 팔 번쩍
    delay(300);
    // 씰룩씰룩 도리도리: 몸을 왼쪽 오른쪽으로 흔들면서 팔과 꼬리도 엇갈리게
    // (바퀴는 천천히 세지게 출발해서, 한쪽에 0.3초는 줘야 진짜 로봇이 움직여요)
    for (int i = 0; i < 3; i++) {
      pet.move(-TURN_SPEED, TURN_SPEED);
      pet.arms(170, 110);
      pet.tail(60);
      delay(300);
      pet.move(TURN_SPEED, -TURN_SPEED);
      pet.arms(110, 170);
      pet.tail(120);
      delay(300);
    }
    pet.stop();
    pet.tail(90);
    pet.arms(0, 0);
  }
  else if (v > SOFT_PRESS) {            // 살짝 쓰다듬으면: 사랑 얼굴 + 꼬리 살랑 + 기분 올라감
    pet.face("love");
    pet.addMood(1);
    pet.tail(70);  delay(120);
    pet.tail(110); delay(120);
    pet.tail(90);
  }
}

// ----- 8주: 표정 카드 -----
void faceCards(int c) {
  if (c == 1) pet.face("happy");
  else if (c == 2) pet.face("sad");
  else if (c == 3) pet.face("surprised");
  else if (c == 4) pet.face("sleepy");
  else if (c == 5) pet.face("love");
  else if (c == 6) pet.face("angry");
}

void setup() {
  myWave(2);
}

void loop() {
  bool cardMode = band.lidOpen();     // 카드 보관함 열림 = 카드 모드, 닫힘 = 운전 모드
  int v = pet.pressure();

  if (!cardMode && v < HARD_PRESS) driveByBand();
  else pet.stop();

  if (v > SOFT_PRESS) {
    touchReact(v);                      // 쓰다듬기는 언제나 먼저 (7주)
  }
  else if (cardMode) {
    int c = pet.card();
    if (c >= 1 && c <= 6) faceCards(c);
    else if (c == 7) sayHello();
    else if (c == 8) sayWelcome();
    else if (c == 9) sayPlay();
    else if (c == 10) sayExcited();
    else if (c == 11) sayFood();
    else if (c == 12) sayWait();
    else if (c == 13) sayOkay();
    else if (c == 14) myCard();
  }
  else faceByMove();
  delay(50);
}
