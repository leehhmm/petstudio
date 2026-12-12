// 펫 로봇 기본 예제: 밴드로 운전하고, 카드와 쓰다듬기에 반응하기
#include <DoroPet.h>

Pet pet(LION, REAL);

void setup() {
  Serial.begin(115200);
  pet.name("보리");
  pet.face("happy");
}

void loop() {
  pet.drive(band.pitch(), band.roll());

  int id = pet.card();
  if (id == CARD_HAPPY) {
    pet.face("happy");
    pet.wag(3);
  } else if (id == CARD_EXCITED) {
    pet.spin();
  } else if (id == CARD_FOOD) {
    pet.forward(150);   // 먹이: 톡톡 쪼아 먹는 시늉
    pet.backward(150);
  }

  if (pet.touched()) {
    pet.face("love");
    pet.wag(2);
  }
  delay(50);
}
