// 8주 · 첫 출동  [정답]
// 한의 쪽지 8장: "준비됐으면 오늘 밤 보내."  → [CCTV 기록실]이 처음 열려요
// 배우는 것: 그리고(&&) · 아니면(!) · 지금까지 만든 것 합치기
// 할 일: 외형을 씌운 뒤, 이 코드를 ☾ 밤 실전으로 바꿔 [오늘 밤 보내기]
Pet pet(LION, SIM);

void loop() {
  // ❓ 운전은 언제 해야 할까요? 장치가 연결돼 있고, "그리고" 카드함이 닫혀 있을 때!
  if (band.connected() && !band.lidOpen()) {
    pet.drive(band.pitch(), band.roll());
    if (abs(band.pitch()) > 10 || abs(band.roll()) > 10) {
      pet.face("happy");
    } else {
      pet.face("normal");
    }
  } else {
    pet.stop();             // ❓ 카드함을 열었거나 신호가 끊기면?
  }

  // 쓰다듬으면 (6주에 만든 반응을 넣어도 돼요)
  if (pet.touched()) {
    pet.face("love");
    pet.wag(2);
  }

  // 카드함이 열려 있으면 카드를 읽어요 (7주의 표정 카드)
  if (band.lidOpen()) {
    int id = pet.card();
    if (id == CARD_HAPPY) pet.face("happy");
    if (id == CARD_LOVE) pet.face("love");
  }
  delay(50);
}
