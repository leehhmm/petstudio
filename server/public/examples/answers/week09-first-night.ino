// [크랭크의 단서 9] 로봇에게 옷을 입혀 주면 이제 준비는 끝이야. 준비됐으면 오늘 밤 로봇을 보내.
// 9주 · 첫 출동 (합치기)
// 오늘 할 일: 지금까지 만든 운전, 표정, 손길을 && 와 ! 로 합쳐요
// ▶ ☀ 낮 연습에서 [▶ 가상 실행]으로 먼저 해 보고, ☾ 밤 실전으로 바꿔 [로봇에 올리기]를 눌러요
// 빈칸(___)을 ❓ 질문을 읽고 채워요. 빈칸이 남아 있으면 공작소가 몇 번째 줄인지 알려 줘요

Pet pet(LION, SIM);

// ===== 내가 정한 값 (공작소가 기억했다가 다음 주 예제에도 채워 줘요) =====
int FRONT_ANGLE = 20;   // 2주: 앞으로 가는 기울기 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)
int BACK_ANGLE = 20;   // 2주: 뒤로 가는 기울기 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)
int TURN_ANGLE = 20;   // 2주: 도는 기울기 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)
int GO_SPEED = 180;   // 3주: 앞으로 가는 세기 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)
int BACK_SPEED = 230;   // 4주: 바닥에서 뒤로 가는 세기 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)
int TURN_SPEED = 200;   // 4주: 바닥에서 도는 세기 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)
int SOFT_PRESS = 300;   // 7주: 살짝 만진 압력 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)
int HARD_PRESS = 3000;   // 7주: 세게 누른 압력 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)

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

// ----- 8주: 표정 카드 -----
void faceCards() {
  int c = pet.card();
  if (c == 1) pet.face("happy");
  else if (c == 2) pet.face("sad");
  else if (c == 3) pet.face("surprised");
  else if (c == 4) pet.face("sleepy");
  else if (c == 5) pet.face("love");
  else if (c == 6) pet.face("angry");
}

void setup() {
}

void loop() {
  bool cardMode = band.lidOpen();      // 카드함이 열려 있으면 true
  int v = pet.pressure();

  // !  는 '아니다' (반대로)       && 는 '그리고' (둘 다 맞아야)
  // ❓ 카드함이 '닫혀 있고' 그리고 '세게 누르지 않았을 때'만 달려요
  if (!cardMode && v < HARD_PRESS) {
    driveByBand();
  }
  else {
    pet.stop();
  }

  if (cardMode) {
    faceCards();                       // 카드 모드: 표정 카드 보기
  }
  // ❓ 카드 모드가 '아니고' 살짝 만지면 사랑 얼굴
  else if (v > SOFT_PRESS) {
    pet.face("love");
  }
  delay(50);
}
