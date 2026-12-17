// ※ 공작소 [예제] 메뉴용 복사본이에요. 원본: firmware/DoroPet/examples/TrainerBand/TrainerBand.ino
// 올리는 법: 웨어러블 기기 보드를 USB로 꽂고 [로봇에 올리기] (Pet 선언이 없는 일반 코드라 낮/밤 상관없이 올라가요)
// 웨어러블 기기 펌웨어 (DORO 보드 + MPU6050 + 보관함 리드 스위치 + 작은 OLED)
// - 기울이는 방향(펫이 움직일 방향)을 웨어러블 기기 OLED에 화살표로 보여 줍니다
// - 손목 기울기를 ESP-NOW로 펫에게 보냅니다 (초당 30번)
// - 펫이 보낸 상태(카드, 압력, 기분, 배고픔)를 받아
//   BLE(Nordic UART)로 웹페이지 펫 공작소에 전달합니다
// 학생이 고치는 코드가 아니라, 수업 전에 웨어러블 기기에 한 번 올려 두는 펌웨어입니다.
#include <Wire.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLE2902.h>
#include <DoroPet.h>  // DoroPacket 구조
#include <U8g2lib.h>

#define KIT_ID 1            // 펫과 같은 번호 (Pet pet(LION, REAL, 1);)
#define PIN_SDA 19          // MPU6050 SDA 핀 (다른 핀에 꽂았으면 여기만 바꿔요)
#define PIN_SCL 23          // MPU6050 SCL 핀
#define OLED_SDA 21         // 웨어러블 기기 OLED SDA 핀 (OLED PIN 헤더). MPU와 같은 핀에 같이 꽂아도 돼요
#define OLED_SCL 22         // 웨어러블 기기 OLED SCL 핀
#define DEAD_ZONE 10        // 이 각도보다 덜 기울이면 '멈춤' (펫 라이브러리 drive()와 같은 값)
#define PIN_LID 13          // 카드 보관함 리드 스위치 (뚜껑 안쪽 자석)
#define LID_OPEN_LEVEL HIGH // 뚜껑이 닫히면 자석이 붙어 스위치가 닫히고 LOW
#define PITCH_SIGN -1       // 앞으로 숙이면 + 가 되게 (우리 웨어러블 기기는 센서가 뒤집혀 달려 있어서 -1). 반대로 나오면 1로 바꿔요
#define ROLL_SIGN 1

// 웨어러블 기기 OLED: 0.96인치 SSD1306 128x64 (I2C, 4핀) 기준.
// 1.3인치(SH1106)면 아래 줄을 U8G2_SH1106_128X64_NONAME_F_HW_I2C 로 바꿔요
U8G2_SSD1306_128X64_NONAME_F_HW_I2C oled(U8G2_R2, U8X8_PIN_NONE, OLED_SCL, OLED_SDA);  // R2 = 화면 180도 뒤집기 (웨어러블 기기에 거꾸로 달려 있어서). 똑바로 보이면 R0
// OLED와 MPU를 같은 핀에 꽂았으면 같은 I2C(Wire)를, 다른 핀이면 MPU는 두 번째 I2C(Wire1)를 써요
TwoWire& mpuBus = (PIN_SDA == OLED_SDA && PIN_SCL == OLED_SCL) ? Wire : Wire1;
bool oledOk = false;

static const uint8_t BCAST[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
#define NUS_SERVICE "6e400001-b5a3-f393-e0a9-e50e24dcca9e"
#define NUS_TX "6e400003-b5a3-f393-e0a9-e50e24dcca9e"
#define NUS_RX "6e400002-b5a3-f393-e0a9-e50e24dcca9e"

BLECharacteristic* tx;
volatile bool bleOn = false;
volatile DoroPacket petStatus = {};
volatile uint32_t petSeen = 0;
float pitchF = 0, rollF = 0, pitch0 = 0, roll0 = 0;

// 웹페이지가 보낸 "NAME:보리" 를 펫에게 전달
class RxCb : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic* c) override {
    String v = c->getValue();
    v.trim();
    bool isName = v.startsWith("NAME:"), isCmd = v.startsWith("CMD:");
    if (!isName && !isCmd) return;
    DoroName n = {};
    n.magic = 'D'; n.type = isName ? 3 : 4; n.kit = KIT_ID;  // 3: 이름, 4: 앱 명령 (만세, 인사 ...)
    strncpy(n.name, v.substring(isName ? 5 : 4).c_str(), sizeof(n.name) - 1);
    for (int i = 0; i < 3; i++) { esp_now_send(BCAST, (uint8_t*)&n, sizeof(n)); delay(20); }
    Serial.printf("[웨어러블 기기] 펫 이름 전달: %s\n", n.name);
  }
};

class ServerCb : public BLEServerCallbacks {
  void onConnect(BLEServer*) override { bleOn = true; }
  void onDisconnect(BLEServer* s) override { bleOn = false; s->getAdvertising()->start(); }
};

volatile uint32_t sentOk = 0, sentFail = 0;
void onSent(const esp_now_send_info_t* info, esp_now_send_status_t st) { if (st == ESP_NOW_SEND_SUCCESS) sentOk++; else sentFail++; }

void onRecv(const esp_now_recv_info_t* info, const uint8_t* data, int len) {
  if (len != sizeof(DoroPacket)) return;
  DoroPacket p;
  memcpy(&p, data, sizeof(p));
  if (p.magic == 'D' && p.type == 2 && p.kit == KIT_ID) { memcpy((void*)&petStatus, &p, sizeof(p)); petSeen = millis(); }
}

void mpuRead(float& pitch, float& roll) {
  mpuBus.beginTransmission(0x68);
  mpuBus.write(0x3B);
  mpuBus.endTransmission(false);
  mpuBus.requestFrom(0x68, 6);
  int16_t ax = (mpuBus.read() << 8) | mpuBus.read();
  int16_t ay = (mpuBus.read() << 8) | mpuBus.read();
  int16_t az = (mpuBus.read() << 8) | mpuBus.read();
  pitch = atan2((float)ax, sqrt((float)ay * ay + (float)az * az)) * 57.2958f;
  roll = atan2((float)ay, (float)az) * 57.2958f;
}

// ---------- 웨어러블 기기 OLED: 펫이 움직일 방향 화살표 ----------
// 펫 라이브러리 drive()와 똑같이 판단해요: 앞뒤 기울기 = 직진·후진, 좌우 기울기 = 제자리 회전 (더 많이 기울인 쪽 하나만)
// (방향 번호를 int로 써요: 아두이노가 함수 선언을 맨 위로 올릴 때 새 타입 이름을 못 찾는 문제를 피하려고)
#define STOP 0
#define FWD 1
#define BACK 2
#define TURN_L 3
#define TURN_R 4
int dirOf(float pitch, float roll, float& power) {
  float f = fabsf(pitch) < DEAD_ZONE ? 0 : constrain(pitch / 45.0f, -1.0f, 1.0f);
  float t = fabsf(roll) < DEAD_ZONE ? 0 : constrain(roll / 45.0f, -1.0f, 1.0f);
  if (f == 0 && t == 0) { power = 0; return STOP; }
  if (fabsf(f) >= fabsf(t)) { power = fabsf(f); return f > 0 ? FWD : BACK; }
  power = fabsf(t);
  return t > 0 ? TURN_R : TURN_L;
}

void drawTurn(bool right) {  // 빙글 도는 굵은 화살표
  uint8_t q = right ? (U8G2_DRAW_UPPER_LEFT | U8G2_DRAW_LOWER_LEFT | U8G2_DRAW_LOWER_RIGHT)
                    : (U8G2_DRAW_UPPER_RIGHT | U8G2_DRAW_LOWER_RIGHT | U8G2_DRAW_LOWER_LEFT);
  for (int r = 14; r <= 19; r++) oled.drawCircle(32, 35, r, q);
  if (right) oled.drawTriangle(31, 7, 31, 29, 45, 18);
  else oled.drawTriangle(33, 7, 33, 29, 19, 18);
}

void drawBand(int d, float power, bool petOn) {
  oled.clearBuffer();
  switch (d) {
    case FWD:  oled.drawTriangle(32, 2, 10, 28, 54, 28); oled.drawBox(24, 28, 17, 32); break;
    case BACK: oled.drawTriangle(32, 62, 10, 36, 54, 36); oled.drawBox(24, 4, 17, 32); break;
    case TURN_L: drawTurn(false); break;
    case TURN_R: drawTurn(true); break;
    default: oled.drawRBox(18, 18, 28, 28, 5); break;  // 멈춤
  }
  const char* l1 = "멈춤"; const char* l2 = "";
  if (d == FWD) l1 = "앞으로";
  else if (d == BACK) l1 = "뒤로";
  else if (d == TURN_L) { l1 = "왼쪽"; l2 = "돌기"; }
  else if (d == TURN_R) { l1 = "오른쪽"; l2 = "돌기"; }
  oled.setFont(u8g2_font_unifont_t_korean2);
  oled.drawUTF8(66, 22, l1);
  oled.drawUTF8(66, 40, l2);
  // 얼마나 세게 기울였는지 (펫 속도)
  oled.drawFrame(66, 50, 58, 10);
  oled.drawBox(68, 52, (int)(54 * power), 6);
  // 오른쪽 위 점: 펫 신호를 받는 중이면 채운 점, 아니면 빈 점
  if (petOn) oled.drawDisc(122, 4, 3); else oled.drawCircle(122, 4, 3);
  oled.sendBuffer();
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LID, INPUT_PULLUP);
  mpuBus.begin(PIN_SDA, PIN_SCL);
  mpuBus.beginTransmission(0x68);
  mpuBus.write(0x6B);
  mpuBus.write(0);  // MPU6050 깨우기
  if (mpuBus.endTransmission() != 0) Serial.printf("[웨어러블 기기] MPU6050을 찾지 못했어요. SDA %d, SCL %d 연결을 확인하세요 (핀은 파일 맨 위 PIN_SDA, PIN_SCL).\n", PIN_SDA, PIN_SCL);
  // 웨어러블 기기 OLED (없어도 웨어러블 기기는 그대로 동작해요)
  Wire.begin(OLED_SDA, OLED_SCL);
  uint8_t oledAddr = 0;
  for (uint8_t a : {0x3C, 0x3D}) { Wire.beginTransmission(a); if (Wire.endTransmission() == 0) { oledAddr = a; break; } }
  oledOk = oledAddr != 0;
  if (oledOk) {
    oled.setI2CAddress(oledAddr * 2);
    oled.begin();
    oled.setBusClock(100000);   // 느리게 해서 선이 길거나 흔들려도 덜 끊기게
    oled.clearBuffer(); oled.setFont(u8g2_font_unifont_t_korean2); oled.drawUTF8(8, 38, "웨어러블 기기 준비 중"); oled.sendBuffer();
  } else Serial.printf("[웨어러블 기기] OLED를 찾지 못했어요 (SDA %d, SCL %d). 화살표 없이 계속해요.\n", OLED_SDA, OLED_SCL);
  // 처음 1초 동안의 자세를 0도로 맞춤 (손목을 편하게 둔 상태)
  for (int i = 0; i < 50; i++) { float p, r; mpuRead(p, r); pitch0 += p / 50; roll0 += r / 50; delay(20); }

  WiFi.mode(WIFI_STA);
  esp_wifi_set_channel(PET_RADIO_CHANNEL, WIFI_SECOND_CHAN_NONE);  // 펫과 같은 채널
  if (esp_now_init() != ESP_OK) Serial.println("[웨어러블 기기] ESP-NOW 시작 실패");
  esp_now_register_recv_cb(onRecv);
  esp_now_register_send_cb(onSent);
  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, BCAST, 6);
  peer.channel = PET_RADIO_CHANNEL;
  peer.ifidx = WIFI_IF_STA;
  esp_now_add_peer(&peer);

  char name[20];
  snprintf(name, sizeof(name), "DORO-BAND-%d", KIT_ID);
  BLEDevice::init(name);
  BLEServer* server = BLEDevice::createServer();
  server->setCallbacks(new ServerCb());
  BLEService* svc = server->createService(NUS_SERVICE);
  tx = svc->createCharacteristic(NUS_TX, BLECharacteristic::PROPERTY_NOTIFY);
  tx->addDescriptor(new BLE2902());
  BLECharacteristic* rx = svc->createCharacteristic(NUS_RX, BLECharacteristic::PROPERTY_WRITE);
  rx->setCallbacks(new RxCb());
  svc->start();
  // 광고 패킷에 이름을, 스캔 응답에 서비스 번호를 나눠 담아요 (윈도우 크롬에서도 목록에 잘 보이게)
  BLEAdvertising* adv = BLEDevice::getAdvertising();
  BLEAdvertisementData advData, scanData;
  advData.setFlags(0x06);
  advData.setName(name);
  scanData.setCompleteServices(BLEUUID(NUS_SERVICE));
  adv->setAdvertisementData(advData);
  adv->setScanResponseData(scanData);
  adv->start();
  Serial.printf("[웨어러블 기기] 준비 완료 · %s · 키트 %d · 무선 채널 %d\n", name, KIT_ID, PET_RADIO_CHANNEL);
}

uint32_t lastSend = 0, lastBle = 0, lastDiag = 0, sendFail = 0, lastOled = 0, lastOledFix = 0;

void loop() {
  float p, r;
  mpuRead(p, r);
  pitchF += ((p - pitch0) * PITCH_SIGN - pitchF) * 0.25f;  // 흔들림 줄이기
  rollF += ((r - roll0) * ROLL_SIGN - rollF) * 0.25f;
  bool lid = digitalRead(PIN_LID) == LID_OPEN_LEVEL;

  uint32_t now = millis();
  if (now - lastSend >= 33) {
    lastSend = now;
    DoroPacket pk = {};
    pk.magic = 'D'; pk.type = 1; pk.kit = KIT_ID;
    pk.pitch = constrain((int)pitchF, -90, 90);
    pk.roll = constrain((int)rollF, -90, 90);
    pk.lid = lid;
    if (esp_now_send(BCAST, (uint8_t*)&pk, sizeof(pk)) != ESP_OK) sendFail++;
  }
  if (bleOn && now - lastBle >= 50) {
    lastBle = now;
    char line[160];
    // pitch,roll,뚜껑,카드,압력,기분,배고픔,표정,이름대기,왼바퀴,오른바퀴,펫살아있음,동물,왼팔,오른팔,자세,그린표정이름
    // 펫 신호가 1초 넘게 없으면 펫 값은 보내지 않아요 (화면 속 펫이 실물을 따라 하지 않게)
    bool petAlive = millis() - petSeen < 1000;
    char fname[21] = {0};
    memcpy(fname, (const void*)petStatus.faceName, 20);
    for (char* q = fname; *q; q++) if (*q == ',' || *q == '\n') *q = ' ';
    snprintf(line, sizeof(line), "%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%s\n", (int)pitchF, (int)rollF, lid, petStatus.card,
             petStatus.pressure, petStatus.mood, petStatus.hunger, petStatus.face, petStatus.flags,
             petAlive ? petStatus.wheelL : 0, petAlive ? petStatus.wheelR : 0, petAlive ? 1 : 0,
             petStatus.species, petStatus.armL, petStatus.armR, petStatus.pose, fname);
    // 블루투스 한 번에 20바이트까지만 확실히 가서, 줄을 20바이트씩 나눠 보내요 (페이지가 줄바꿈으로 다시 합쳐요)
    size_t n = strlen(line);
    for (size_t i = 0; i < n; i += 20) {
      size_t len = n - i < 20 ? n - i : 20;
      tx->setValue((uint8_t*)line + i, len);
      tx->notify();
    }
  }
  // 웨어러블 기기 OLED 화살표 (초당 10번)
  if (oledOk && now - lastOled >= 100) {
    lastOled = now;
    float power;
    // 앞으로 기울이면 '앞으로', 뒤로 기울이면 '뒤로'가 나와요 (방향은 맨 위 PITCH_SIGN 하나로 맞춰요)
    int d = dirOf(pitchF, rollF, power);
    drawBand(d, power, millis() - petSeen < 1000);
  }
  // OLED가 흔들림·정전기로 꺼지거나 멈춰도 3초마다 다시 켜 줘요 (화면이 잠깐 깜빡일 수 있어요)
  if (oledOk && now - lastOledFix >= 3000) {
    lastOledFix = now;
    oled.initDisplay();
    oled.setPowerSave(0);
  }
  // 5초마다 웨어러블 기기 상태를 시리얼에 알려 줘요
  if (now - lastDiag > 5000) {
    lastDiag = now;
    Serial.printf("[웨어러블 기기] 키트 %d · 기울기 앞뒤 %d 좌우 %d · 펫 신호 %s · 5초 동안 보낸 신호 %u개 (실패 %u)\n", KIT_ID, (int)pitchF, (int)rollF,
                  millis() - petSeen < 1000 ? "받는 중" : "없음", (unsigned)sentOk, (unsigned)(sentFail + sendFail));
    sendFail = 0; sentOk = 0; sentFail = 0;
  }
  delay(5);
}
