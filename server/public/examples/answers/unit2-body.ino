// 2단원 묶음 (4~6주): 운전 + 표정 + 몸짓
// 그동안 만든 것을 하나로 합친 완성본이에요. 결석했거나 처음부터 다시 할 때 올려요
// 맨 위 '내가 정한 값'만 채우면 바로 돌아가요 (공작소가 기억한 값이 있으면 자동으로 채워져요)
// ▶ ☀ 낮 연습에서 [▶ 가상 실행]으로 먼저 해 보고, ☾ 밤 실전으로 바꿔 [로봇에 올리기]를 눌러요

Pet pet(LION, SIM);

// ===== 내가 정한 값 (공작소가 기억했다가 다음 주 예제에도 채워 줘요) =====
int FRONT_ANGLE = 20;   // 2주: 앞으로 가는 기울기 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)
int BACK_ANGLE = 20;   // 2주: 뒤로 가는 기울기 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)
int TURN_ANGLE = 20;   // 2주: 도는 기울기 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)
int GO_SPEED = 180;   // 3주: 앞으로 가는 세기 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)
int BACK_SPEED = 230;   // 4주: 바닥에서 뒤로 가는 세기 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)
int TURN_SPEED = 200;   // 4주: 바닥에서 도는 세기 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)
int STRONG_TILT = 40;   // 5주: 놀라는 기울기 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)
int ARM_UP = 150;   // 6주: 팔 올리는 각도 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)
int ARM_DOWN = 90;   // 6주: 팔 내리는 각도 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)
int WAVE_TIME = 250;   // 6주: 한 번 흔드는 시간 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)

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

void setup() {
  myWave(2);   // 켜지면 인사부터
}

void loop() {
  driveByBand();
  faceByMove();
  delay(50);
}
