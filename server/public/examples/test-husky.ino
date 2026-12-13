// HuskyLens 카드 테스트: 카드를 보여 주면 번호와 이름을 알려 주고, 얼굴 카드는 OLED 표정도 바꿔요
// 연결: HuskyLens T(초록) → 5번, R(파랑) → 15번, +(빨강) → 5V, -(검정) → GND
// HuskyLens 준비: 기능을 'Tag Recognition'으로 바꾸고, 설정에서 Learn Multiple을 켠 뒤
//                 1번(happy)부터 13번(괜찮아)까지 순서대로 학습시켜요 (HuskyLens ID = 카드 번호)
//                 프로토콜은 UART 9600
// 실물: 툴바에서 REAL로 바꾸고 업로드 → 카드를 보여 주면 시리얼에 번호가 나와요
Pet pet(LION, SIM);

void setup() {
  Serial.begin(115200);
  Serial.println("카드를 HuskyLens 앞에 보여 주세요");
}

void loop() {
  int id = pet.card();
  if (id != CARD_NONE) {
    Serial.print("카드 ");
    Serial.print(id);
    Serial.print("번: ");
    if (id == CARD_HAPPY) { Serial.println("happy"); pet.face("happy"); }
    else if (id == CARD_SAD) { Serial.println("sad"); pet.face("sad"); }
    else if (id == CARD_SURPRISED) { Serial.println("surprised"); pet.face("surprised"); }
    else if (id == CARD_SLEEPY) { Serial.println("sleepy"); pet.face("sleepy"); }
    else if (id == CARD_LOVE) { Serial.println("love"); pet.face("love"); }
    else if (id == CARD_ANGRY) { Serial.println("angry"); pet.face("angry"); }
    else if (id == CARD_HELLO) Serial.println("안녕");
    else if (id == CARD_WELCOME) Serial.println("반가워");
    else if (id == CARD_PLAY) Serial.println("놀자");
    else if (id == CARD_EXCITED) Serial.println("신난다");
    else if (id == CARD_FOOD) Serial.println("먹이");
    else if (id == CARD_WAIT) Serial.println("기다려");
    else if (id == CARD_OKAY) Serial.println("괜찮아");
    else Serial.println("나만의 카드");
  }
  delay(50);
}
