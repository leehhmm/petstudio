// [크랭크의 단서 8] 먼저 표정 카드로 연습해 보자.
// 8주 ② 표정 카드 따라 하기
// 오늘 할 일: 카드 1~6번을 보면 그 표정을 지어요
// ▶ ☀ 낮 연습에서 [▶ 가상 실행]으로 먼저 해 보고, ☾ 밤 실전으로 바꿔 [로봇에 올리기]를 눌러요
// 빈칸(___)을 ❓ 질문을 읽고 채워요. 빈칸이 남아 있으면 공작소가 몇 번째 줄인지 알려 줘요

Pet pet(LION, SIM);

void setup() {
}

void loop() {
  int c = pet.card();   // 새로 본 카드 번호 (카드 한 장에 한 번만 알려 줘요. 없으면 -1)

  if (c == 1) {
    pet.face("happy");
  }
  else if (c == 2) {
    pet.face("sad");
  }
  else if (c == 3) {
    // ❓ 3번 카드는 놀란 얼굴이에요. 표정 이름은?
    pet.face("surprised");
  }
  else if (c == 4) {
    pet.face("sleepy");
  }
  // ❓ 사랑(love) 카드는 몇 번이었죠? ([카드] 탭에서 확인)
  else if (c == 5) {
    pet.face("love");
  }
  else if (c == 6) {
    pet.face("angry");
  }
  delay(50);
}
