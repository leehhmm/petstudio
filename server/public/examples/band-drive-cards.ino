// 문양 보관함(카드함)으로 운전 모드와 카드 모드 나누기
Pet pet(LION, SIM);

void setup() {
  Serial.begin(115200);
}

void loop() {
  if (band.lidOpen() == false) {
    // 운전 모드: 보관함이 닫혀 있으면 손목으로 운전
    pet.drive(band.pitch(), band.roll());
  } else {
    // 카드 모드: 보관함을 열면 멈추고 문양 카드를 읽어요
    pet.stop();
    int id = pet.card();
    // 0~5 얼굴 연습 카드: 그 표정을 지어요
    if (id == CARD_HAPPY) {
      pet.face("happy");
    } else if (id == CARD_SAD) {
      pet.face("sad");
    } else if (id == CARD_SURPRISED) {
      pet.face("surprised");
    } else if (id == CARD_SLEEPY) {
      pet.face("sleepy");
    } else if (id == CARD_LOVE) {
      pet.face("love");
    } else if (id == CARD_ANGRY) {
      pet.face("angry");
    }
    // 6~12 말 카드: 로봇이 몸짓으로 말을 전해요
    else if (id == CARD_HELLO) {          // 안녕: 한 팔 흔들기
      pet.hello();
    } else if (id == CARD_WELCOME) {      // 반가워: 두 팔 번쩍
      pet.raise();
    } else if (id == CARD_PLAY) {         // 놀자: 꼬리 흔들기
      pet.wag(5);
    } else if (id == CARD_EXCITED) {      // 신난다: 제자리 빙글
      pet.spin();
    } else if (id == CARD_FOOD) {         // 먹이: 앞뒤로 톡톡 쪼아 먹기
      pet.face("happy");
      pet.forward(150);
      pet.backward(150);
      pet.forward(150);
      pet.backward(150);
    } else if (id == CARD_WAIT) {         // 기다려: 멈춰서 양팔을 번갈아 천천히 (털 고르기)
      pet.stop();
      pet.leftArm(60);
      delay(500);
      pet.leftArm(0);
      pet.rightArm(60);
      delay(500);
      pet.rightArm(0);
    } else if (id == CARD_OKAY) {         // 괜찮아: 다 멈추고 눈만 천천히 깜빡
      pet.stop();
      pet.face("blink");
      delay(800);
      pet.face("normal");
      delay(800);
      pet.face("blink");
      delay(800);
      pet.face("normal");
    }
  }

  // 머리를 쓰다듬으면
  if (pet.touched()) {
    pet.face("love");
    pet.wag(1);
  }
  delay(50);
}
