// 중간발표 시연
// 1) 웨어러블 기기를 기울이면 펫이 움직여요: 앞뒤 = 직진·후진, 좌우 = 제자리 회전. 움직이는 동안 기쁜 표정
// 2) 펫 공작소의 [만세] 버튼: 기쁜 표정으로 두 팔 번쩍
// 3) 펫 공작소의 [인사] 버튼: 사랑 표정으로 한 팔 까딱까딱
// 4) 그 밖에는 기본 표정
// 펫 보드에 이 코드, 웨어러블 기기 보드에 '웨어러블 기기 펌웨어'를 올리고, 펫 공작소에서 [웨어러블 기기 연결]을 눌러 두세요
Pet pet(LION, REAL);
bool wasMoving = true;

void setup() {
  Serial.begin(115200);
}

void loop() {
  int cmd = pet.command();
  if (cmd == CMD_RAISE) {
    pet.stop();
    Serial.println("만세!");
    pet.face("happy");
    pet.raise();          // 두 팔을 번쩍 들었다 내려요
    pet.face("normal");
    wasMoving = false;
  }
  if (cmd == CMD_HELLO) {
    pet.stop();
    Serial.println("안녕!");
    pet.face("love");
    pet.wave(3);          // 오른팔을 3번 까딱까딱
    pet.face("normal");
    wasMoving = false;
  }

  if (band.connected()) pet.drive(band.pitch(), band.roll());
  else pet.stop();

  // 10도보다 많이 기울이면 움직이는 중 (펫 drive()와 같은 기준)
  bool moving = band.connected() && (abs(band.pitch()) >= 10 || abs(band.roll()) >= 10);
  if (moving != wasMoving) {
    wasMoving = moving;
    pet.face(moving ? "happy" : "normal");
  }
  delay(30);
}
