// 살살 쓰다듬으면 좋아하고, 세게 누르면 싫어해요
Pet pet(LION, SIM);

void loop() {
  int f = pet.pressure();
  if (f > 3000) {
    pet.face("angry");
    pet.backward(300);
  } else if (f > 300) {
    pet.face("love");
    pet.wag(1);
  } else {
    pet.face("normal");
  }
  delay(50);
}
