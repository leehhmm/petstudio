// 압력센서(FSR) 테스트: 누르는 세기를 숫자로 확인해요
// 실물: 펫 보드에 압력센서를 연결하고 REAL로 바꿔 업로드 → 시리얼 모니터에서 숫자 확인
// 가상: 아래 '머리 쓰다듬기' 버튼을 누르고 있으면 값이 올라가요
// 핀 번호는 펫 라이브러리(DoroPet.h)의 PET_PIN_FSR 이에요 (지금 36번)
Pet pet(LION, SIM);

void setup() {
  Serial.begin(115200);
  Serial.println("압력센서를 눌러 보세요!");
}

void loop() {
  int value = pet.pressure();   // 0(안 누름) ~ 4095(세게 누름)

  Serial.print("압력: ");
  Serial.print(value);

  if (pet.touched()) {          // 300보다 크면 쓰다듬는 중
    Serial.println("  <- 쓰다듬는 중!");
    pet.face("love");
  } else {
    Serial.println("");
    pet.face("normal");
  }
  delay(200);
}
