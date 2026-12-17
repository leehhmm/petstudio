// 웨어러블 기기 테스트: 카드 보관함 리밋 스위치 (GPIO 13)
// 웨어러블 기기 보드에 올리는 코드예요 (펫 X). 올린 뒤 [시리얼 모니터]를 115200으로 열어요
// 연결: 스위치 COM → GND, NO → GPIO 13
//   안 눌렀는데 '눌림'이 나오면 → 선이 NC에 꽂혀 있어요 (NO로 옮겨요)
//   눌러도 안 바뀌면 → 13번 선을 뽑아 보세요. 뽑아도 '눌림'이면 13번이 GND와 붙어 있어요

#define PIN_SW  13
#define PIN_LED 2     // ESP32 보드의 파란 LED

int last = -1;
int count = 0;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_SW, INPUT_PULLUP);   // 안 눌리면 HIGH, 눌리면 LOW
  pinMode(PIN_LED, OUTPUT);
  Serial.println("리밋 스위치 테스트 시작! 스위치를 눌렀다 떼 보세요.");
}

void loop() {
  int v = digitalRead(PIN_SW);
  digitalWrite(PIN_LED, v == LOW ? HIGH : LOW);
  if (v != last) {
    if (v == LOW) {
      count++;
      Serial.print("눌림 (LOW) · 누른 횟수 ");
      Serial.println(count);
    } else {
      Serial.println("떼짐 (HIGH)");
    }
    last = v;
  }
  delay(20);
}
