// 카드 탭에서 만든 14번 카드에 나만의 동작 연결하기
Pet pet(LION, SIM);

void doMyCard() {
  pet.face("happy");
  pet.spin();
  pet.wag(3);
  pet.hello();
}

void loop() {
  int id = pet.card();
  if (id == 14) {
    doMyCard();
  }
  delay(50);
}
