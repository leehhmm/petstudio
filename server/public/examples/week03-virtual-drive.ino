// 앞으로 기울이면 앞으로, 옆으로 기울이면 회전
Pet pet(MONKEY, SIM);

void loop() {
  int p = band.pitch();
  int r = band.roll();
  if (p > 20) {
    pet.move(180, 180);
  } else if (p < -20) {
    pet.move(-150, -150);
  } else if (r > 20) {
    pet.move(150, -150);
  } else if (r < -20) {
    pet.move(-150, 150);
  } else {
    pet.stop();
  }
  delay(30);
}
