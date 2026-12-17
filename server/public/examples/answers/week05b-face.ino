// [크랭크의 단서 5] 네가 맡은 동물이 좋아할 만한 얼굴을 직접 그려 줘.
// 5주 ② 상황에 맞는 표정
// 오늘 할 일: [표정 만들기]에서 그린 얼굴을 상황에 맞게 바꿔요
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
// ❓ 몇 도보다 세게 기울이면 놀란 얼굴을 할까요?
int STRONG_TILT = 40;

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

void setup() {
}

void loop() {
  driveByBand();
  int p = band.pitch();
  int r = band.roll();

  // abs(숫자) 는 - 를 떼고 크기만 봐요 (abs(-30) = 30)
  if (abs(p) > STRONG_TILT || abs(r) > STRONG_TILT) {
    pet.face("surprised");           // 세게 기울이면 놀람
  }
  else if (abs(p) > FRONT_ANGLE || abs(r) > TURN_ANGLE) {
    // ❓ 움직이고 있을 때는 어떤 얼굴? (happy, love ...)
    pet.face("happy");
  }
  else {
    // ❓ 가만히 있을 때 얼굴은?
    pet.face("normal");
  }
  delay(50);
}
