// 2주 · 장치가 깨어나다  [정답]
// 한의 쪽지 2장: "로봇을 만들기 전에, 먼저 연습장에서 신호 보내는 법을 익혀."
// 배우는 것: 센서 값 읽기 · 기준값 · 조건문 if / else if
// 할 일: [밴드 연결]로 웨어러블 장치를 붙이고, [센서 그래프] 탭에서 기울기 숫자를 먼저 봐요.
Pet pet(LION, SIM);

void setup() {
  Serial.begin(115200);
}

void loop() {
  int p = band.pitch();   // 앞뒤 기울기 (앞으로 숙이면 +, 뒤로 젖히면 -)
  int r = band.roll();    // 좌우 기울기 (오른쪽 +, 왼쪽 -)
  Serial.print("앞뒤 ");
  Serial.print(p);
  Serial.print("  좌우 ");
  Serial.println(r);

  // ❓ 몇 도부터 "앞으로 기울였다"로 볼까요? 손이 조금 떨려도 움직이지 않게 그래프를 보고 정해요
  if (p > 20) {
    pet.move(180, 180);          // 앞으로
  }
  // ❓ 뒤로 기울이면 숫자가 어떻게 되나요? (+ 일까요, - 일까요?)
  else if (p < -20) {
    pet.move(-150, -150);        // 뒤로
  }
  else if (r > 20) {
    pet.move(140, -140);         // 오른쪽으로 돌기 (미리 적어 뒀어요)
  }
  else if (r < -20) {
    pet.move(-140, 140);         // 왼쪽으로 돌기
  }
  else {
    pet.stop();              // ❓ 기울이지 않았을 때 펫은 무엇을 해야 할까요?
  }
  delay(100);
}
