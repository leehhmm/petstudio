// 먹이 카드: 펫마다 좋아하는 먹이가 달라요 (보관함을 열어 카드 모드로)
Pet pet(PENGUIN, SIM);

void setup() {
  pet.name("콩이");
}

void loop() {
  // 문양 보관함이 열려 있을 때만 먹이 카드를 읽어요
  if (band.lidOpen()) {
    pet.stop();
    int id = pet.card();
    if (id == CARD_FISH) {
      pet.eat("fish");
    } else if (id == CARD_BANANA) {
      pet.eat("banana");
    } else if (id == CARD_MEAT) {
      pet.eat("meat");
    } else if (id == CARD_SNACK) {
      pet.eat("snack");
    }
  } else {
    pet.drive(band.pitch(), band.roll());
  }

  if (pet.hunger() > 70) {
    pet.face("sad");
  }
  delay(50);
}
