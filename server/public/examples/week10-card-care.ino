// 카드로 말 걸기: 말 카드를 보여 주면 로봇이 몸짓으로 동물에게 전해요 (보관함을 열어 카드 모드로)
//   먹이(10)  : 앞뒤로 톡톡 쪼아 먹는 시늉 → "같이 먹자"
//   기다려(11): 멈춰서 양팔을 번갈아 천천히 → "여기 있자"
//   괜찮아(12): 다 멈추고 눈만 천천히 깜빡 → "무섭지 않아" (표정 만들기에서 'blink' 표정을 그려 두세요)
Pet pet(PENGUIN, SIM);

void setup() {
  pet.name("콩이");
}

void loop() {
  // 문양 보관함이 열려 있을 때만 카드를 읽어요
  if (band.lidOpen()) {
    pet.stop();
    int id = pet.card();
    if (id == CARD_FOOD) {
      pet.face("happy");
      pet.forward(150);
      pet.backward(150);
      pet.forward(150);
      pet.backward(150);
    } else if (id == CARD_WAIT) {
      pet.leftArm(60);
      delay(500);
      pet.leftArm(0);
      pet.rightArm(60);
      delay(500);
      pet.rightArm(0);
    } else if (id == CARD_OKAY) {
      pet.face("blink");
      delay(800);
      pet.face("normal");
      delay(800);
      pet.face("blink");
      delay(800);
      pet.face("normal");
    }
  } else {
    pet.drive(band.pitch(), band.roll());
  }
  delay(50);
}
