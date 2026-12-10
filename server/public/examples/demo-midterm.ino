// 중간발표 시연: 밴드로 운전하면 표정과 팔이 함께 바뀌어요
// - 앞으로 기울이기: 앞으로 가며 기쁜 표정, 두 팔을 들어요
// - 뒤로 기울이기: 뒤로 가며 놀란 표정
// - 오른쪽/왼쪽 기울이기: 그 방향으로 제자리 회전, 사랑 표정, 도는 쪽 팔을 들어요
// - 문양 보관함 열기: 만세!
// - 밴드 신호가 없으면: 멈추고 졸린 표정
// 실물 펫 보드에 올리고, 밴드 보드에는 '트레이너 밴드 펌웨어'를 올려 두세요
Pet pet(LION, REAL);
int lastState = -1;

void setup() {
  Serial.begin(115200);
}

void loop() {
  int state;
  if (!band.connected()) state = 9;          // 밴드 신호 없음
  else if (band.lidOpen()) state = 5;        // 보관함 열림
  else {
    int p = band.pitch(), r = band.roll();
    if (abs(p) < 10 && abs(r) < 10) state = 0;   // 거의 안 기울임 → 멈춤
    else if (abs(p) >= abs(r)) state = p > 0 ? 1 : 2;
    else state = r > 0 ? 3 : 4;
  }

  if (state == 9) pet.stop();
  else pet.drive(band.pitch(), band.roll());

  if (state != lastState) {                  // 상태가 바뀔 때만 표정과 팔을 바꿔요
    lastState = state;
    if (state == 0) { pet.face("normal");    pet.arms(0, 0);     Serial.println("멈춤"); }
    if (state == 1) { pet.face("happy");     pet.arms(120, 120); Serial.println("앞으로!"); }
    if (state == 2) { pet.face("surprised"); pet.arms(0, 0);     Serial.println("뒤로!"); }
    if (state == 3) { pet.face("love");      pet.arms(0, 150);   Serial.println("오른쪽으로 빙글"); }
    if (state == 4) { pet.face("love");      pet.arms(150, 0);   Serial.println("왼쪽으로 빙글"); }
    if (state == 5) { pet.face("happy");     pet.raise();        Serial.println("만세!"); }
    if (state == 9) { pet.face("sleepy");    pet.arms(0, 0);     Serial.println("밴드를 기다리는 중..."); }
  }
  delay(30);
}
