// 9주 · 말 가르치기 ①  (CCTV: 로봇이 들어가자 동물이 피했다)  [정답]
// 배우는 것: 카드 하나를 몸짓 하나로 · 만들어 둔 함수 다시 쓰기
// 할 일: 먼저 종이에 카드 네 장의 몸짓을 설계하고, 함수 안을 내 몸짓으로 채워요
//        친구에게 몸짓만 보여 주고 무슨 카드인지 맞혀 보게 해요
Pet pet(LION, SIM);

void sayHello() {         // 안녕: 한 팔로 인사
  pet.face("happy");
  pet.wave(2);
  pet.face("normal");
}

void sayWelcome() {       // 반가워: 두 팔 번쩍
  pet.face("love");
  pet.raise();          // ❓ 두 팔을 번쩍 드는 함수는 무엇이었죠?
  pet.face("normal");
}

void sayPlay() {          // 놀자: 꼬리 신나게
  pet.face("happy");
  pet.wag(5);           // ❓ 꼬리를 몇 번 흔들까요?
  pet.face("normal");
}

void sayExcited() {       // 신난다: 내 몸짓을 직접 만들어요
  pet.face("happy");
  pet.spin();
  // ❓ 여기에 한 줄 더 넣어 나만의 신나는 몸짓을 만들어요 (예: pet.flap(3);)
  pet.flap(3);
  pet.face("normal");
}

void loop() {
  if (band.lidOpen()) {
    pet.stop();
    int id = pet.card();
    if (id == CARD_HELLO) sayHello();
    if (id == CARD_WELCOME) sayWelcome();
    if (id == CARD_PLAY) sayPlay();     // ❓ 놀자 카드에는 어떤 함수를 이을까요?
    if (id == CARD_EXCITED) sayExcited();
  } else {
    pet.drive(band.pitch(), band.roll());
  }
  delay(50);
}
