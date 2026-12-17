// [크랭크의 단서 7] 겁먹은 동물은 세게 부딪혀 오고, 편해진 동물은 살짝 기대 와. 로봇이 그 차이를 느낄 수 있어야 해.
// 7주 ② 손길에 따라 기분 바꾸기
// 오늘 할 일: 압력을 단계로 나누고, 변수에 기분을 모아요
// ▶ ☀ 낮 연습에서 [▶ 가상 실행]으로 먼저 해 보고, ☾ 밤 실전으로 바꿔 [로봇에 올리기]를 눌러요
// 빈칸(___)을 ❓ 질문을 읽고 채워요. 빈칸이 남아 있으면 공작소가 몇 번째 줄인지 알려 줘요

Pet pet(LION, SIM);

// ===== 내가 정한 값 (공작소가 기억했다가 다음 주 예제에도 채워 줘요) =====
// ❓ 이 숫자보다 크면 '살짝' 만진 거예요 (7주 ①에서 적어 둔 숫자를 보고 정해요)
int SOFT_PRESS = ___;
// ❓ 이 숫자보다 크면 '세게' 누른 거예요
int HARD_PRESS = ___;

int mood = 50;   // 로봇의 기분 (0 ~ 100). 값을 담아 두는 상자를 '변수'라고 해요

void setup() {
  Serial.begin(115200);
}

void loop() {
  int v = pet.pressure();

  if (v > HARD_PRESS) {
    pet.face("surprised");
    mood = mood - 2;               // 세게 누르면 기분이 내려가요
  }
  else if (v > SOFT_PRESS) {
    pet.face("love");
    // ❓ 살짝 쓰다듬으면 기분을 얼마나 올릴까요?
    mood = mood + ___;
  }
  else {
    pet.face("normal");
  }
  mood = constrain(mood, 0, 100);  // 0보다 작거나 100보다 커지지 않게

  Serial.print("기분: ");
  Serial.println(mood);
  delay(100);
}
