// [크랭크의 단서 2]
//   연습장에서 가상 로봇을 네 신호로 움직여 봐. 얼마나
//   기울여야 움직일지는 네가 정해.
// 2주 · 장치 & 가상펫: 기울기로 조종하기
// 오늘 할 일: 손목 기울기 숫자를 보고, 몇 도부터 움직일지 정해요
// ▶ 먼저 ☀ 낮 연습 → [▶ 가상 실행]
//   그다음 ☾ 밤 실전 → [로봇에 올리기]
// 빈칸(___)은 바로 위 ❓ 질문을 읽고 채워요

Pet pet(LION, SIM);

// ===== 내가 정한 값 (공작소가 기억해요) =====
// ❓ 앞으로 몇 도보다 많이 기울이면 앞으로 갈까요? ([센서 그래프] 탭에서 숫자를 보고 정해요)
int FRONT_ANGLE = 20;
// ❓ 뒤로 몇 도보다 많이 기울이면 뒤로 갈까요? (뒤는 - 쪽이지만 여기엔 숫자만 적어요)
int BACK_ANGLE = 20;
// ❓ 옆으로 몇 도보다 많이 기울이면 돌까요?
int TURN_ANGLE = 20;

void setup() {
  Serial.begin(115200);    // 시리얼 모니터와 이야기할 준비
}

void loop() {
  int p = band.pitch();    // 앞뒤 기울기 (앞 +, 뒤 -)
  int r = band.roll();     // 좌우 기울기 (오른쪽 +, 왼쪽 -)

  // 숫자를 시리얼 모니터에 찍어 봐요
  Serial.print("앞뒤: ");
  Serial.print(p);
  Serial.print("   좌우: ");
  Serial.println(r);

  if (p > FRONT_ANGLE) {
    pet.move(180, 180);      // 앞으로 (바퀴 이야기는 3주에 자세히 해요)
  }
  // ❓ 뒤로 기울였을 때: p 가 얼마보다 작으면? (BACK_ANGLE 앞에 - 를 붙여요)
  else if (p < -BACK_ANGLE) {
    pet.move(-220, -220);    // 뒤로
  }
  else if (r > TURN_ANGLE) {
    pet.move(150, -150);     // 오른쪽으로 돌기
  }
  else if (r < -TURN_ANGLE) {
    pet.move(-150, 150);     // 왼쪽으로 돌기
  }
  else {
    // ❓ 아무 쪽으로도 안 기울였으면 로봇은 어떻게 할까요? (멈추는 함수)
    pet.stop();
  }
  delay(50);
}
