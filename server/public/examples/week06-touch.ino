// 6주 · 손길을 느끼다
// 한의 쪽지 6장: "겁먹은 동물은 세게 부딪혀 오고, 편해진 동물은 살짝 기대 와. 로봇이 그 차이를 알아야 해."
// 배우는 것: 값을 여러 단계로 나누기(else if) · 변수에 값을 모으기
// 할 일: [센서 그래프] 탭에서 살짝 / 보통 / 세게 눌렀을 때 숫자를 재서 관찰 일지에 적어요
Pet pet(LION, SIM);
int mood = 50;     // 로봇의 기분 (0 ~ 100)

void loop() {
  int f = pet.pressure();

  // ❓ 세 단계의 기준값을 내가 잰 숫자로 정해요. 큰 숫자부터 검사해요
  if (f > ___) {             // 세게
    pet.face("surprised");
    pet.arms(40, 40);             // 팔이 움찔
    delay(300);
    pet.arms(0, 0);
  }
  else if (f > ___) {         // 보통
    pet.face("happy");
    mood = mood + 1;
  }
  else if (f > ___) {         // 살짝
    pet.face("love");
    pet.wag(1);
    mood = mood + ___;          // ❓ 살짝 기대면 기분이 얼마나 오를까요?
  }
  else {
    pet.face("normal");
  }

  // ❓ 기분이 얼마나 차면 만세를 할까요?
  if (mood > ___) {
    pet.raise();
    mood = 50;                    // 다시 처음부터
  }
  Serial.print("압력 ");
  Serial.print(f);
  Serial.print("  기분 ");
  Serial.println(mood);
  delay(150);
}
