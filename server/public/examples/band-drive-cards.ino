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
    // 0~3 동작
    if (id == CARD_RAISE) {
      pet.raise();
    } else if (id == CARD_HELLO) {
      pet.hello();
    } else if (id == CARD_TAIL) {
      pet.wag(3);
    } else if (id == CARD_SPIN) {
      pet.spin();
    }
    // 4~9 표정
    else if (id == CARD_HAPPY) {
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
    // 10~12 먹이
    else if (id == CARD_FISH) {
      pet.eat("fish");
    } else if (id == CARD_BANANA) {
      pet.eat("banana");
    } else if (id == CARD_MEAT) {
      pet.eat("meat");
    }
  }

  // 머리를 쓰다듬으면
  if (pet.touched()) {
    pet.face("love");
    pet.wag(1);
  }
  delay(50);
}
