// 4주 · 로봇의 얼굴  [정답]
// 한의 쪽지 4장: "동물은 얼굴을 먼저 봐. 내가 만든 얼굴은 다 무서워했어. 네가 그려 줘."
// 배우는 것: 조건문 if / else 로 상황에 맞는 표정 고르기
// 할 일: [표정 만들기] 탭에서 내 동물 표정을 그려 저장하고, 그 이름을 아래 빈칸에 써도 돼요
Pet pet(LION, SIM);

void loop() {
  int p = band.pitch();
  int r = band.roll();
  pet.drive(p, r);

  // ❓ 아주 세게 기울이면 로봇이 깜짝 놀란 얼굴을 하게 해요. 몇 도부터가 "세게"일까요?
  if (abs(p) > 40 || abs(r) > 40) {
    pet.face("surprised");
  }
  // ❓ 움직이고 있을 때는 어떤 표정이 좋을까요?
  else if (abs(p) > 10 || abs(r) > 10) {
    pet.face("happy");
  }
  // ❓ 가만히 있을 때는요?
  else {
    pet.face("normal");
  }
  delay(100);
}
