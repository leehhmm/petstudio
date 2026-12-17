// [크랭크의 단서 3] 바퀴 두 개만으로 앞으로도, 뒤로도, 제자리에서 돌 수도 있단다.
// 3주 ① 바퀴 모터 직접 돌리기
// 오늘 할 일: 모터 핀에 세기를 직접 줘서 바퀴를 돌려요 (진짜 아두이노 코드)
// ▶ 진짜 아두이노 코드라서 연습장(가상 펫)은 따라 하지 않아요. 로봇 보드를 USB로 꽂고 [보드에 올리기]를 눌러요
// 빈칸(___)을 ❓ 질문을 읽고 채워요. 빈칸이 남아 있으면 공작소가 몇 번째 줄인지 알려 줘요

// 로봇을 손에 들거나 바퀴가 바닥에 안 닿게 놓고 해요!
// 모터 하나는 핀 두 개로 움직여요. 한쪽 핀에 세기를 주면 앞으로, 다른 쪽 핀에 주면 뒤로 돌아요.
#define LEFT_FWD   26   // 왼쪽 바퀴 앞으로
#define LEFT_BACK  27   // 왼쪽 바퀴 뒤로
#define RIGHT_FWD   4   // 오른쪽 바퀴 앞으로
#define RIGHT_BACK 18   // 오른쪽 바퀴 뒤로

void setup() {
  pinMode(LEFT_FWD, OUTPUT);    // 핀을 '내보내는 핀'으로 정해요
  pinMode(LEFT_BACK, OUTPUT);
  pinMode(RIGHT_FWD, OUTPUT);
  pinMode(RIGHT_BACK, OUTPUT);
}

void loop() {
  // 1) 두 바퀴 앞으로: analogWrite(핀, 세기)  세기는 0 ~ 255
  analogWrite(LEFT_FWD, 200);
  analogWrite(LEFT_BACK, 0);
  analogWrite(RIGHT_FWD, 200);
  analogWrite(RIGHT_BACK, 0);
  delay(1000);

  // 2) 멈추기: 모든 핀에 0
  analogWrite(LEFT_FWD, 0);
  analogWrite(RIGHT_FWD, 0);
  delay(1000);

  // 3) 두 바퀴 뒤로
  // ❓ 뒤로 가려면 어느 핀에 세기를 줘야 할까요?
  analogWrite(LEFT_BACK, 220);
  analogWrite(RIGHT_BACK, 220);
  delay(1000);
  analogWrite(LEFT_BACK, 0);
  analogWrite(RIGHT_BACK, 0);
  delay(1000);

  // 4) 제자리에서 오른쪽으로 돌기: 왼쪽 바퀴는 앞으로, 오른쪽 바퀴는 뒤로
  analogWrite(LEFT_FWD, 200);
  // ❓ 오른쪽 바퀴를 뒤로 돌리는 핀은?
  analogWrite(RIGHT_BACK, 200);
  delay(1000);
  analogWrite(LEFT_FWD, 0);
  analogWrite(RIGHT_BACK, 0);
  delay(2000);
}

// 바퀴를 한 번 움직이는 데 네 줄이나 썼죠?
// 이 네 줄을 한 줄로 묶어 둔 함수가 pet.move(왼쪽 세기, 오른쪽 세기) 예요 → 3주 ②에서 써 봐요
