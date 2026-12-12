// 7주 · 로봇의 눈  [정답]
// 한의 쪽지 7장: "네 신호를 로봇이 알아볼 수 있게 카드를 만들어 뒀어."
// 배우는 것: 카드 번호를 == 로 비교하기 · 카메라가 알아보는 거리와 각도
// 할 일: 카드를 0번부터 12번까지 순서대로 허스키렌즈에 학습시키고, 표정 카드(0~5)를 보여 줘요
//        가까이 · 멀리 · 비스듬히 보여 주면서 언제 알아보는지 반응 표를 채워요
Pet pet(LION, SIM);

void loop() {
  int id = pet.card();        // 새로 본 카드 번호 (없으면 -1)
  if (id >= 0) {
    Serial.print("카드 ");
    Serial.println(id);
  }

  if (id == CARD_HAPPY) {
    pet.face("happy");
  }
  if (id == CARD_SAD) {
    pet.face("sad");
  }
  // ❓ 놀란 얼굴 카드(2번)를 보면 어떤 표정을 할까요?
  if (id == CARD_SURPRISED) {
    pet.face("surprised");
  }
  // ❓ 3번 카드의 이름은 무엇일까요? [카드] 탭에서 찾아봐요
  if (id == CARD_SLEEPY) {
    pet.face("sleepy");
  }
  if (id == CARD_LOVE) {
    pet.face("love");
  }
  // ❓ 화난 얼굴 카드(5번)도 직접 이어 봐요
  if (id == CARD_ANGRY) {
    pet.face("angry");
  }
  delay(50);
}
