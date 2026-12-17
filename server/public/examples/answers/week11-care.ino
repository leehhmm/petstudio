// [크랭크의 단서 11] 이제 돌봐 줄 차례야. 빈 카드 하나를 남겨 뒀어. 네가 동물에게 꼭 하고 싶은 말을 적고, 그 행동을 직접 만들어 봐.
// 11주 · 로봇의 말 ② 돌보기와 나만의 행동
// 오늘 할 일: 먹이·기다려·괜찮아 몸짓을 만들고, 14번 나만의 카드에 내 행동을 넣어요
// ▶ ☀ 낮 연습에서 [▶ 가상 실행]으로 먼저 해 보고, ☾ 밤 실전으로 바꿔 [로봇에 올리기]를 눌러요
// 빈칸(___)을 ❓ 질문을 읽고 채워요. 빈칸이 남아 있으면 공작소가 몇 번째 줄인지 알려 줘요

Pet pet(LION, SIM);

// ===== 내가 정한 값 (공작소가 기억했다가 다음 주 예제에도 채워 줘요) =====
int ARM_UP = 150;   // 6주: 팔 올리는 각도 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)
int ARM_DOWN = 90;   // 6주: 팔 내리는 각도 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)
int WAVE_TIME = 250;   // 6주: 한 번 흔드는 시간 · 앞 주에 정한 값 (공작소가 기억한 값으로 바꿔 줘요)

// ----- 6주에 만든 손 흔들기 (기억나죠?) -----
void myWave(int times) {
  for (int i = 0; i < times; i++) {
    pet.rightArm(ARM_UP);   delay(WAVE_TIME);
    pet.rightArm(ARM_DOWN); delay(WAVE_TIME);
  }
  pet.rightArm(0);
}

// 11 먹이: 두 팔을 앞으로 내밀어 먹이 건네기
void sayFood() {
  pet.face("happy");
  // ❓ 두 팔을 '앞으로' 내밀려면 몇 도? (0 내림, 90 앞, 180 위)
  pet.leftArm(90);
  pet.rightArm(90);
  delay(1500);
  pet.leftArm(0);
  pet.rightArm(0);
  pet.face("normal");
}

// 12 기다려: 가만히 멈추고 졸린 얼굴
void sayWait() {
  pet.stop();
  pet.face("sleepy");
  // ❓ 몇 초 기다릴까요? (1000 = 1초)
  delay(3000);
  pet.face("normal");
}

// 13 괜찮아: 천천히 꼬리 흔들며 사랑 얼굴
void sayOkay() {
  pet.face("love");
  for (int i = 0; i < 3; i++) {
    pet.tail(70);  delay(400);
    pet.tail(110); delay(400);
  }
  pet.tail(90);
  pet.face("normal");
}

// 14 나만의 카드: 내가 동물에게 꼭 하고 싶은 말과 그 행동
void myCard() {
  // ❓ 내 행동을 만들어요 (표정, 팔, 꼬리, 바퀴, delay 를 섞어서)
  pet.face("love"); myWave(2);
}

void setup() {
}

void loop() {
  int c = pet.card();
  if (c == 11) sayFood();
  else if (c == 12) sayWait();
  else if (c == 13) sayOkay();
  // ❓ 나만의 카드는 몇 번?
  else if (c == 14) myCard();
  delay(50);
}
