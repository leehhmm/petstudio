// 5주 · 로봇의 팔과 꼬리  [정답]
// 한의 쪽지 5장: "말은 동물에게 안 통해. 몸으로 보여 줘야 해."
// 배우는 것: 순서대로 움직이기 · delay로 시간 주기 · 반복(for) · 내 함수 만들기
// 할 일: 오른쪽 [만세] [인사] 버튼을 눌러 로봇에게 명령을 보내요
Pet pet(LION, SIM);

// 나만의 인사 몸짓 (함수 이름은 바꿔도 돼요)
void myHello() {
  pet.face("love");
  // ❓ 팔을 몇 번 흔들까요?
  for (int i = 0; i < 3; i++) {
    pet.rightArm(170);    // ❓ 팔을 몇 도까지 들까요? (0 = 내림, 180 = 끝까지)
    delay(250);           // ❓ 얼마나 빨리 흔들까요? 숫자가 작을수록 빨라요
    pet.rightArm(110);
    delay(250);
  }
  pet.rightArm(0);
  pet.wag(2);                 // 꼬리도 흔들어요
  pet.face("normal");
}

void loop() {
  int cmd = pet.command();
  if (cmd == CMD_RAISE) {
    pet.raise();              // 만세 (미리 만들어진 몸짓)
  }
  if (cmd == CMD_HELLO) {
    myHello();            // ❓ 인사 버튼을 누르면 어떤 함수를 부를까요?
  }
  delay(50);
}
