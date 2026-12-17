// [크랭크의 단서 5] 동물은 상대의 얼굴을 먼저 봐. 점 하나하나가 표정이 된단다.
// 5주 ① OLED에 직접 그리기
// 오늘 할 일: U8g2 로 점과 도형을 찍어 얼굴을 그려요 (진짜 아두이노 코드)
// ▶ 진짜 아두이노 코드라서 연습장(가상 펫)은 따라 하지 않아요. 로봇 보드를 USB로 꽂고 [보드에 올리기]를 눌러요
// 빈칸(___)을 ❓ 질문을 읽고 채워요. 빈칸이 남아 있으면 공작소가 몇 번째 줄인지 알려 줘요

#include <U8g2lib.h>   // OLED 그림 그리기 라이브러리

// 펫 얼굴 OLED (128 x 64 점, RES 선은 23번 핀)
U8G2_SSD1309_128X64_NONAME0_F_HW_I2C oled(U8G2_R0, 23);

void setup() {
  oled.begin();
}

void loop() {
  // 1) 뜬 눈 얼굴
  oled.clearBuffer();               // 그림판 지우기
  oled.drawDisc(40, 28, 8);         // 왼쪽 눈: drawDisc(가로 x, 세로 y, 반지름)
  // ❓ 오른쪽 눈은 가로 몇에 그려야 왼쪽 눈과 마주 볼까요? (화면 가로는 0 ~ 127)
  oled.drawDisc(___, 28, 8);
  oled.drawLine(54, 48, 74, 48);    // 입: drawLine(x1, y1, x2, y2)
  oled.sendBuffer();                // 그림판을 화면으로 보내기
  delay(2000);

  // 2) 눈 감은 얼굴 (깜빡)
  oled.clearBuffer();
  oled.drawLine(32, 28, 48, 28);
  oled.drawLine(80, 28, 96, 28);
  oled.drawLine(54, 48, 74, 48);
  oled.sendBuffer();
  // ❓ 눈 감은 얼굴을 몇 밀리초 보여 줘야 깜빡이는 것처럼 보일까요?
  delay(___);
}

// 이렇게 점을 하나하나 찍는 대신, [표정 만들기] 탭에서 그린 그림을
// 이름 하나로 불러오는 함수가 pet.face("happy") 예요 → 5주 ②에서 써 봐요
