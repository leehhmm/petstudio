// [크랭크의 단서 8] 상자 안 카드에는 내가 동물들에게 하고 싶었던 말들이 들어 있어. 로봇이 카드를 알아보게 가르쳐 줘.
// 8주 ① 허스키렌즈로 카드 번호 읽기
// 오늘 할 일: HUSKYLENS 라이브러리로 카드 번호를 읽어요 (진짜 아두이노 코드)
// ▶ 진짜 아두이노 코드라서 연습장(가상 펫)은 따라 하지 않아요. 로봇 보드를 USB로 꽂고 [보드에 올리기]를 눌러요
// 빈칸(___)을 ❓ 질문을 읽고 채워요. 빈칸이 남아 있으면 공작소가 몇 번째 줄인지 알려 줘요

#include <HUSKYLENS.h>   // 허스키렌즈 라이브러리

HUSKYLENS huskylens;

void setup() {
  Serial.begin(115200);
  // 허스키렌즈와 이야기하는 선: 9600 빠르기, 받는 핀 5, 보내는 핀 15
  Serial2.begin(9600, SERIAL_8N1, 5, 15);
  while (!huskylens.begin(Serial2)) {     // 연결될 때까지 다시 해요
    Serial.println("허스키렌즈 연결 중...");
    delay(200);
  }
  Serial.println("허스키렌즈 연결 완료!");
}

void loop() {
  // request(): 지금 보이는 것을 물어봐요   available(): 대답이 있나요?
  if (huskylens.request() && huskylens.available()) {
    HUSKYLENSResult r = huskylens.read();   // 대답 하나 꺼내기
    Serial.print("카드 번호: ");
    // ❓ 학습한 카드 번호는 r 의 어디에 들어 있을까요? (대문자 두 글자)
    Serial.println(r.___);
  }
  delay(100);
}

// 이걸 한 줄로 줄인 함수가 pet.card() 예요 → 8주 ②
