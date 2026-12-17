// 웨어러블 기기 테스트: 작은 OLED (SSD1306 128x64, SDA 21, SCL 22)
// 웨어러블 기기 보드에 올리는 코드예요 (펫 X). 화면에 글자와 숫자가 1초마다 바뀌면 정상이에요
// 글자가 거꾸로 보이면 U8G2_R2 를 U8G2_R0 으로 바꿔요
#include <Wire.h>
#include <U8g2lib.h>

#define OLED_SDA 21
#define OLED_SCL 22
U8G2_SSD1306_128X64_NONAME_F_HW_I2C oled(U8G2_R2, U8X8_PIN_NONE, OLED_SCL, OLED_SDA);

int n = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin(OLED_SDA, OLED_SCL);
  Wire.beginTransmission(0x3C);
  if (Wire.endTransmission() == 0) {
    Serial.println("OLED 찾았어요 (주소 0x3C)");
  } else {
    Serial.println("OLED를 못 찾았어요. SDA 21, SCL 22, VCC, GND 연결을 확인하세요.");
  }
  oled.begin();
}

void loop() {
  oled.clearBuffer();
  oled.setFont(u8g2_font_unifont_t_korean2);
  oled.drawUTF8(14, 28, "웨어러블 기기 OLED 확인");
  oled.setCursor(52, 52);
  oled.print(n);
  oled.drawFrame(0, 0, 128, 64);
  oled.sendBuffer();
  n++;
  delay(1000);
}
