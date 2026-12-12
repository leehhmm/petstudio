// 10주 · 말 가르치기 ②  (CCTV: 동물이 로봇 옆에 잠깐 멈춰 섰다)  [정답]
// 배우는 것: 반복(for)으로 같은 동작 되풀이 · delay로 기다리는 시간 정하기
//   먹이(10)  : 앞뒤로 톡톡 쪼아 먹는 시늉 → "같이 먹자"
//   기다려(11): 멈춰서 양팔을 번갈아 천천히 → "여기 있자"
//   괜찮아(12): 다 멈추고 눈만 천천히 깜빡 → "무섭지 않아"
Pet pet(LION, SIM);

void showFood() {
  pet.face("happy");
  // ❓ 몇 번 쪼아 먹는 시늉을 할까요?
  for (int i = 0; i < 3; i++) {
    pet.forward(150);
    pet.backward(150);
  }
  pet.face("normal");
}

void showWait() {
  pet.stop();
  for (int i = 0; i < 2; i++) {
    pet.leftArm(60);
    delay(600);           // ❓ 천천히 보여 주려면 얼마나 기다릴까요?
    pet.leftArm(0);
    pet.rightArm(60);
    delay(600);
    pet.rightArm(0);
  }
}

void showOkay() {
  pet.stop();
  // ❓ 눈을 몇 번 깜빡일까요? 아주 천천히 해야 동물이 안심해요
  for (int i = 0; i < 3; i++) {
    pet.face("blink");      // ❓ 눈 감은 표정의 이름은?
    delay(800);
    pet.face("normal");
    delay(800);
  }
}

void loop() {
  if (band.lidOpen()) {
    pet.stop();
    int id = pet.card();
    if (id == CARD_FOOD) showFood();
    if (id == CARD_WAIT) showWait();
    if (id == CARD_OKAY) showOkay();
  } else {
    pet.drive(band.pitch(), band.roll());
  }
  delay(50);
}
