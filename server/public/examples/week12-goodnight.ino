// 12주 · 잘 자  (CCTV: 마지막 밤)
// 이번 주는 빈칸이 없어요. "잘 자" 카드(14번)에 보여 줄 몸짓을 처음부터 직접 만들어요
// 생각해 볼 것: 동물이 편하게 잠들려면 로봇은 어떤 표정, 어떤 속도로 움직여야 할까요?
// 막히면: 시리얼 모니터에 Serial.println("여기까지 옴"); 을 넣어 어디서 멈췄는지 찾아요
Pet pet(LION, SIM);

void goodNight() {
  // 여기에 나만의 "잘 자" 몸짓을 만들어요
  pet.stop();
  pet.face("sleepy");
}

void loop() {
  if (band.lidOpen()) {
    pet.stop();
    int id = pet.card();
    if (id == 14) {
      goodNight();
    }
    // 9 ~ 11주에 만든 카드 반응도 여기에 붙여 넣어요
  } else {
    pet.drive(band.pitch(), band.roll());
  }
  delay(50);
}
