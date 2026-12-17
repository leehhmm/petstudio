// [크랭크의 단서 4] 연습장에서는 잘 돌던 로봇이 진짜로는 덜 돌지? 바닥도, 무게도, 배터리도 달라. 그게 진짜 세상이야.
// 4주 · 첫걸음 (실물 보정)
// 오늘 할 일: 진짜 로봇이 내 신호대로 움직이도록 숫자를 고쳐요
// ▶ ☀ 낮 연습에서 [▶ 가상 실행]으로 먼저 해 보고, ☾ 밤 실전으로 바꿔 [로봇에 올리기]를 눌러요
// 빈칸(___)을 ❓ 질문을 읽고 채워요. 빈칸이 남아 있으면 공작소가 몇 번째 줄인지 알려 줘요

Pet pet(LION, SIM);

// ===== 내가 정한 값 (공작소가 기억했다가 다음 주 예제에도 채워 줘요) =====
int FRONT_ANGLE = 20;   // 2주: 앞으로 가는 기울기 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)
int BACK_ANGLE = 20;   // 2주: 뒤로 가는 기울기 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)
int TURN_ANGLE = 20;   // 2주: 도는 기울기 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)
int GO_SPEED = 180;   // 3주: 앞으로 가는 세기 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)
int TURN_TIME = 1400;   // 3주: 제자리 한 바퀴 시간 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)
// ❓ 바닥에서 뒤로 잘 가려면 세기를 얼마나 줘야 할까요? (연습장 숫자로는 바닥에서 몸이 걸려 잘 못 가요)
int BACK_SPEED = ___;
// ❓ 바닥에서 제자리 돌기 세기는?
int TURN_SPEED = ___;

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
  Serial.begin(115200);
  // 시험: 제자리 한 바퀴. 진짜 로봇이 딱 한 바퀴 도는지 보고 TURN_TIME 을 고쳐요
  pet.move(TURN_SPEED, -TURN_SPEED);
  delay(TURN_TIME);
  pet.stop();
  delay(1000);
}

void loop() {
  driveByBand();
  delay(50);
}
