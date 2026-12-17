// [크랭크의 단서 6] 로봇에게 팔과 꼬리를 달아 주고, 인사하는 법부터 가르쳐 줘. 얼마나 높이, 얼마나 빠르게 흔들지는 네가 정해.
// 6주 ② 내 몸짓 함수 만들기
// 오늘 할 일: 각도와 기다리는 시간을 반복해서 내 몸짓 함수를 만들어요
// ▶ ☀ 낮 연습에서 [▶ 가상 실행]으로 먼저 해 보고, ☾ 밤 실전으로 바꿔 [로봇에 올리기]를 눌러요
// 빈칸(___)을 ❓ 질문을 읽고 채워요. 빈칸이 남아 있으면 공작소가 몇 번째 줄인지 알려 줘요

Pet pet(LION, SIM);

// ===== 내가 정한 값 (공작소가 기억했다가 다음 주 예제에도 채워 줘요) =====
// ❓ 손 흔들 때 팔을 몇 도까지 올릴까요?
int ARM_UP = ___;
// ❓ 내릴 때는 몇 도까지?
int ARM_DOWN = ___;
// ❓ 한 번 움직이고 몇 밀리초 기다릴까요? (작을수록 빨라요)
int WAVE_TIME = ___;

// 내 몸짓 함수 ① 오른팔로 손 흔들기
void myWave(int times) {
  for (int i = 0; i < times; i++) {   // times 번 반복
    pet.rightArm(ARM_UP);
    delay(WAVE_TIME);
    pet.rightArm(ARM_DOWN);
    delay(WAVE_TIME);
  }
  pet.rightArm(0);                     // 끝나면 팔 내리기
}

// 내 몸짓 함수 ② 꼬리 흔들기 (꼬리는 90도가 가운데)
void myTail(int times) {
  for (int i = 0; i < times; i++) {
    pet.tail(60);
    delay(200);
    // ❓ 반대쪽으로는 몇 도? (90에서 60과 같은 만큼 반대로)
    pet.tail(___);
    delay(200);
  }
  pet.tail(90);
}

void setup() {
}

void loop() {
  // ❓ 손을 몇 번 흔들까요?
  myWave(___);
  delay(1000);
  myTail(3);
  delay(1000);
}
