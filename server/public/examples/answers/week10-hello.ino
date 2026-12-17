// [크랭크의 단서 10] 동물들은 자기와 같은 외형뿐만 아니라 같은 행동을 해야 무서워하지 않아. 로봇이 동물과 똑같은 행동을 하도록 만들어야 해.
// 10주 · 로봇의 말 ① 인사하기
// 오늘 할 일: 안녕·반가워·놀자·신난다 카드를 보면 내 동물다운 몸짓을 해요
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

// 7 안녕: 한 팔로 인사
void sayHello() {
  pet.face("happy");
  // ❓ 손을 몇 번 흔들까요? (내 동물은 빠르게? 천천히?)
  myWave(2);
  pet.face("normal");
}

// 8 반가워: 두 팔을 같이 올렸다 내리기
void sayWelcome() {
  pet.face("love");
  for (int i = 0; i < 2; i++) {
    pet.leftArm(ARM_UP);
    // ❓ 오른팔도 같이 올려요. 어떤 함수?
    pet.rightArm(ARM_UP);
    delay(WAVE_TIME);
    pet.leftArm(0);
    pet.rightArm(0);
    delay(WAVE_TIME);
  }
  pet.face("normal");
}

// 9 놀자: 꼬리 흔들며 제자리 반 바퀴
void sayPlay() {
  pet.face("happy");
  pet.move(150, -150);
  for (int i = 0; i < 3; i++) {
    pet.tail(60);  delay(150);
    pet.tail(120); delay(150);
  }
  pet.stop();
  pet.tail(90);
  pet.face("normal");
}

// 10 신난다: 내가 만들어요! (팔, 꼬리, 바퀴, 표정을 섞어 봐요)
void sayExcited() {
  pet.face("love");
  // ❓ 신나는 몸짓을 만들어요. 예) myWave(3); 또는 pet.move(...); delay(...);
  myWave(3);
  pet.face("normal");
}

void setup() {
}

void loop() {
  int c = pet.card();
  // ❓ 안녕 카드는 몇 번이었죠?
  if (c == 7) sayHello();
  else if (c == 8) sayWelcome();
  else if (c == 9) sayPlay();
  else if (c == 10) sayExcited();
  delay(50);
}
