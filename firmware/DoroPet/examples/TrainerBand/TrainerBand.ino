// 트레이너 밴드 펌웨어 (DORO 보드 + MPU6050 + 보관함 리드 스위치)
// - 손목 기울기를 ESP-NOW로 펫에게 보냅니다 (초당 30번)
// - 펫이 보낸 상태(카드, 압력, 기분, 배고픔)를 받아
//   BLE(Nordic UART)로 웹페이지 펫 공작소에 전달합니다
// 학생이 고치는 코드가 아니라, 수업 전에 밴드에 한 번 올려 두는 펌웨어입니다.
#include <Wire.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLE2902.h>
#include <DoroPet.h>  // DoroPacket 구조

#define KIT_ID 1            // 펫과 같은 번호 (Pet pet(LION, REAL, 1);)
#define PIN_SDA 21          // MPU6050 SDA 핀 (다른 핀에 꽂았으면 여기만 바꿔요)
#define PIN_SCL 22          // MPU6050 SCL 핀
#define PIN_LID 13          // 문양 보관함 리드 스위치 (뚜껑 안쪽 자석)
#define LID_OPEN_LEVEL HIGH // 뚜껑이 닫히면 자석이 붙어 스위치가 닫히고 LOW
#define PITCH_SIGN 1        // 밴드를 차는 방향에 따라 -1로 바꿔요
#define ROLL_SIGN 1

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
    if (!v.startsWith("NAME:")) return;
    DoroName n = {};
    n.magic = 'D'; n.type = 3; n.kit = KIT_ID;
    strncpy(n.name, v.substring(5).c_str(), sizeof(n.name) - 1);
    for (int i = 0; i < 3; i++) { esp_now_send(BCAST, (uint8_t*)&n, sizeof(n)); delay(20); }
    Serial.printf("[밴드] 펫 이름 전달: %s\n", n.name);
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
  Wire.beginTransmission(0x68);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(0x68, 6);
  int16_t ax = (Wire.read() << 8) | Wire.read();
  int16_t ay = (Wire.read() << 8) | Wire.read();
  int16_t az = (Wire.read() << 8) | Wire.read();
  pitch = atan2((float)ax, sqrt((float)ay * ay + (float)az * az)) * 57.2958f;
  roll = atan2((float)ay, (float)az) * 57.2958f;
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LID, INPUT_PULLUP);
  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.beginTransmission(0x68);
  Wire.write(0x6B);
  Wire.write(0);  // MPU6050 깨우기
  if (Wire.endTransmission() != 0) Serial.printf("[밴드] MPU6050을 찾지 못했어요. SDA %d, SCL %d 연결을 확인하세요 (핀은 파일 맨 위 PIN_SDA, PIN_SCL).\n", PIN_SDA, PIN_SCL);
  // 처음 1초 동안의 자세를 0도로 맞춤 (손목을 편하게 둔 상태)
  for (int i = 0; i < 50; i++) { float p, r; mpuRead(p, r); pitch0 += p / 50; roll0 += r / 50; delay(20); }

  WiFi.mode(WIFI_STA);
  esp_wifi_set_channel(PET_RADIO_CHANNEL, WIFI_SECOND_CHAN_NONE);  // 펫과 같은 채널
  if (esp_now_init() != ESP_OK) Serial.println("[밴드] ESP-NOW 시작 실패");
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
  Serial.printf("[밴드] 준비 완료 · %s · 키트 %d · 무선 채널 %d\n", name, KIT_ID, PET_RADIO_CHANNEL);
}

uint32_t lastSend = 0, lastBle = 0, lastDiag = 0, sendFail = 0;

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
    char line[96];
    // pitch,roll,뚜껑,카드,압력,기분,배고픔,표정,이름대기
    // 펫 신호가 1초 넘게 없으면 바퀴 값은 0으로 (화면 속 펫이 멈추게)
    bool petAlive = millis() - petSeen < 1000;
    snprintf(line, sizeof(line), "%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n", (int)pitchF, (int)rollF, lid, petStatus.card,
             petStatus.pressure, petStatus.mood, petStatus.hunger, petStatus.face, petStatus.flags,
             petAlive ? petStatus.wheelL : 0, petAlive ? petStatus.wheelR : 0);
    // 블루투스 한 번에 20바이트까지만 확실히 가서, 줄을 20바이트씩 나눠 보내요 (페이지가 줄바꿈으로 다시 합쳐요)
    size_t n = strlen(line);
    for (size_t i = 0; i < n; i += 20) {
      size_t len = n - i < 20 ? n - i : 20;
      tx->setValue((uint8_t*)line + i, len);
      tx->notify();
    }
  }
  // 5초마다 밴드 상태를 시리얼에 알려 줘요
  if (now - lastDiag > 5000) {
    lastDiag = now;
    Serial.printf("[밴드] 키트 %d · 기울기 앞뒤 %d 좌우 %d · 펫 신호 %s · 5초 동안 보낸 신호 %u개 (실패 %u)\n", KIT_ID, (int)pitchF, (int)rollF,
                  millis() - petSeen < 1000 ? "받는 중" : "없음", (unsigned)sentOk, (unsigned)(sentFail + sendFail));
    sendFail = 0; sentOk = 0; sentFail = 0;
  }
  delay(5);
}
