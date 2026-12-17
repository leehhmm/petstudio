// 바퀴 모터 테스트: 웨어러블 기기 없이 앞 → 뒤 → 왼쪽 → 오른쪽 순서로 움직여요
// 펫 보드(DORO 보드)의 M1 단자 = 왼쪽 바퀴, M2 단자 = 오른쪽 바퀴
// 1. 툴바에서 REAL로 바꾸고 펫 보드에 업로드해요
// 2. 바퀴가 바닥에 닿지 않게 펫을 들고 확인해요
// 3. 방향이 반대인 바퀴는 모터 선 두 가닥(+, -)을 바꿔 꽂으면 돼요
// 모터 전원은 USB만으로는 약해요. 보드 전원 잭(배터리)을 연결하고 전원 스위치를 켜요.
Pet pet(LION, SIM);

void setup() {
  Serial.begin(115200);
  Serial.println("모터 테스트 시작! 3초 뒤에 움직여요.");
  delay(3000);
}

void loop() {
  Serial.println("앞으로");
  pet.forward(1000);
  delay(500);

  Serial.println("뒤로");
  pet.backward(1000);
  delay(500);

  Serial.println("왼쪽으로 돌기");
  pet.left(800);
  delay(500);

  Serial.println("오른쪽으로 돌기");
  pet.right(800);
  delay(2000);
}
