// 11주 · 나만의 말  (CCTV: 동물이 로봇과 몸 하나 거리까지 다가왔다)  [정답]
// 한의 마지막 쪽지: "이제 네 말을 만들어."
// 배우는 것: 인공지능은 데이터로 배워요 · 단계 변수(step)로 순서 있는 밤 루틴 만들기
// 할 일 ①: 나만의 카드를 그려 13번으로 학습시켜요. 한 각도로만 학습할 때와 여러 각도·거리로 학습할 때를 비교해요
// 할 일 ②: 카드를 정해진 순서대로 보여 주면 마지막에 나만의 몸짓이 나와요
Pet pet(LION, SIM);
int step = 0;       // 루틴이 몇 번째 단계까지 왔는지

void myCard() {      // 13번 카드: 나만의 몸짓
  pet.face("love");
  pet.hug();
  pet.wag(3);
}

void loop() {
  if (!band.lidOpen()) {
    pet.drive(band.pitch(), band.roll());
    delay(50);
    return;
  }
  pet.stop();
  int id = pet.card();
  if (id < 0) {
    delay(50);
    return;
  }

  // 밤 루틴: 안녕 → 먹이 → 괜찮아 → 13번 (순서를 바꿔도 돼요)
  if (step == 0 && id == CARD_HELLO) {
    pet.wave(2);
    step = 1;
  }
  else if (step == 1 && id == CARD_FOOD) {
    pet.forward(150);
    pet.backward(150);
    step = 2;               // ❓ 다음 단계 번호는?
  }
  else if (step == 2 && id == CARD_OKAY) {   // ❓ 세 번째로 보여 줄 카드는?
    pet.face("blink");
    delay(800);
    pet.face("normal");
    step = 3;
  }
  else if (step == 3 && id == 13) {          // ❓ 나만의 카드 번호는?
    myCard();
    Serial.println("밤 루틴 완성!");
    step = 0;
  }
  else {
    pet.face("sad");            // 순서가 틀리면 처음부터
    delay(500);
    pet.face("normal");
    step = 0;
  }
  Serial.print("단계 ");
  Serial.println(step);
  delay(50);
}
