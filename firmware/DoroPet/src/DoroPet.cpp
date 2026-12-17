#include "DoroPet.h"
// 예전 DoroPet.h(핀만 바꿔 둔 파일)를 그대로 써도 컴파일되게, 없는 설정은 기본값으로 채워요
#ifndef PET_MOTOR_L_REVERSE
#define PET_MOTOR_L_REVERSE 0
#endif
#ifndef PET_MOTOR_R_REVERSE
#define PET_MOTOR_R_REVERSE 0
#endif
#ifndef PET_MOTOR_SWAP
#define PET_MOTOR_SWAP 0
#endif
#ifndef PET_TURN_POWER
#define PET_TURN_POWER 255
#endif
#ifndef PET_ARM_L_REVERSE
#define PET_ARM_L_REVERSE 0
#endif
#ifndef PET_ARM_R_REVERSE
#define PET_ARM_R_REVERSE 0
#endif
#ifndef PET_PIN_OLED_RST
#define PET_PIN_OLED_RST -1
#endif
#ifndef PET_MAX_SPEED
#define PET_MAX_SPEED 255   // 바퀴 최고 출력 (255가 최대). 보드가 자꾸 재시작하면 200으로 낮춰요 (2026-12-13 200 → 255)
#endif
#ifndef PET_RAMP_STEP
#define PET_RAMP_STEP 12    // 20ms마다 올리는 양 (작을수록 부드럽게 출발, 0→200까지 약 0.35초)
#endif
#ifndef PET_RADIO_CHANNEL
#define PET_RADIO_CHANNEL 1
#endif
#include <Wire.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <U8g2lib.h>
#include <HUSKYLENS.h>
#include <Preferences.h>

Pet* Pet::instance = nullptr;

// ---------- 그린 표정 목록 ----------
static const char* gFaceName[PET_MAX_FACES];
static const uint8_t* gFaceBits[PET_MAX_FACES];
static int8_t gFaceSpecies[PET_MAX_FACES];
static int gFaceCount = 0;
static const char* BASE_FACE_NAMES[] = {"normal", "happy", "sad", "surprised", "sleepy", "love", "angry"};
bool Pet::addFace(const char* name, const uint8_t* bits, int species) {
  if (gFaceCount >= PET_MAX_FACES) return false;
  gFaceName[gFaceCount] = name;
  gFaceBits[gFaceCount] = bits;
  gFaceSpecies[gFaceCount] = species;
  gFaceCount++;
  return true;
}
PetFaceReg::PetFaceReg(const char* name, const uint8_t* bits, int species) { Pet::addFace(name, bits, species); }
// 이 펫 종류 전용 그림을 먼저, 없으면 모든 동물 공통 그림을 찾아요 (없으면 -1)
int Pet::findFace(const char* name) {
  for (int i = 0; i < gFaceCount; i++) if (gFaceSpecies[i] == _species && !strcmp(name, gFaceName[i])) return i;
  for (int i = 0; i < gFaceCount; i++) if (gFaceSpecies[i] < 0 && !strcmp(name, gFaceName[i])) return i;
  return -1;
}
Band band;

static U8G2_SSD1309_128X64_NONAME0_F_HW_I2C oled(U8G2_R0, PET_PIN_OLED_RST >= 0 ? PET_PIN_OLED_RST : U8X8_PIN_NONE);
static HUSKYLENS husky;
static bool huskyOk = false;
static const uint8_t BCAST[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
static SemaphoreHandle_t lock;

static const char* FAV[] = {"fish", "banana", "meat"};
static const char* SPECIES_KO[] = {"PENGUIN", "MONKEY", "LION"};

// ---------- Band ----------
int Band::pitch() { if (Pet::instance) { Pet::instance->ensure(); return Pet::instance->bandPitch; } return 0; }
int Band::roll() { if (Pet::instance) { Pet::instance->ensure(); return Pet::instance->bandRoll; } return 0; }
bool Band::lidOpen() { if (Pet::instance) { Pet::instance->ensure(); return Pet::instance->bandLid; } return false; }
bool Band::connected() { return Pet::instance && millis() - Pet::instance->bandSeen < 500; }

// ---------- ESP-NOW ----------
// 무선 진단: 밴드 신호가 안 올 때 이유를 시리얼에 알려 줘요
static volatile uint32_t gRxAll = 0, gRxBand = 0, gRxBadSize = 0, gRxOtherKit = 0;
static volatile uint8_t gOtherKit = 0;
static void onRecv(const esp_now_recv_info_t* info, const uint8_t* data, int len) {
  gRxAll++;
  if (!Pet::instance || len < 3 || data[0] != 'D') return;
  if (data[1] == 1 && len != sizeof(DoroPacket)) { gRxBadSize++; return; }
  if (data[1] == 1) { DoroPacket p; memcpy(&p, data, sizeof(p)); gRxBand++; if (p.kit != Pet::instance->kit()) { gRxOtherKit++; gOtherKit = p.kit; } Pet::instance->onPacket(p); }
  else if (data[1] == 3 && len == sizeof(DoroName)) { DoroName n; memcpy(&n, data, sizeof(n)); Pet::instance->onName(n); }
  else if (data[1] == 4 && len == sizeof(DoroName)) { DoroName n; memcpy(&n, data, sizeof(n)); Pet::instance->onCommand(n); }
}

static void serviceThunk(void* arg) { ((Pet*)arg)->serviceTask(); }

// ---------- Pet ----------
Pet::Pet(PetSpecies species, PetMode mode, uint8_t kit) : _species(species), _mode(mode), _kit(kit) { instance = this; }

void Pet::ensure() { if (!_started) begin(); }

void Pet::begin() {
  if (_started) return;
  _started = true;
  Serial.begin(115200);
  lock = xSemaphoreCreateMutex();
  // 바퀴: 20kHz PWM
  const int pins[4] = {PET_PIN_M1A, PET_PIN_M1B, PET_PIN_M2A, PET_PIN_M2B};
  for (int p : pins) { ledcAttach(p, 20000, 8); ledcWrite(p, 0); }
  const int servos[3] = {PET_PIN_TAIL, PET_PIN_ARM_L, PET_PIN_ARM_R};
  for (int p : servos) if (p >= 0) ledcAttach(p, 50, 14);
  servoDeg(PET_PIN_TAIL, 90);
  arms(0, 0);
  analogReadResolution(12);
  // OLED
  // 전원을 막 켰을 때 OLED가 ESP32보다 늦게 깨어나는 경우가 있어서 잠깐 기다렸다가 켜요
  delay(250);
  Wire.begin(PET_PIN_SDA, PET_PIN_SCL);
  Wire.setClock(400000);
  oled.begin();
  delay(50);
  oled.begin();   // 한 번 더 초기화 (콜드 부팅 때 첫 초기화를 놓치는 모듈 대비)
  // HuskyLens: 태그 인식 모드
  Serial2.begin(9600, SERIAL_8N1, PET_PIN_HL_RX, PET_PIN_HL_TX);
  for (int i = 0; i < 5 && !huskyOk; i++) { huskyOk = husky.begin(Serial2); if (!huskyOk) delay(100); }
  if (huskyOk) husky.writeAlgorithm(ALGORITHM_TAG_RECOGNITION);
  else Serial.printf("[펫] HuskyLens를 찾지 못했어요. T(초록)선은 %d번, R(파랑)선은 %d번에 연결됐는지 (안 되면 두 선을 바꿔 꽂아 보세요), HuskyLens 설정이 UART 9600인지 확인하세요.\n", PET_PIN_HL_RX, PET_PIN_HL_TX);
  // ESP-NOW
  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);  // 무선 절전을 꺼서 밴드 신호를 놓치지 않게
  esp_wifi_set_channel(PET_RADIO_CHANNEL, WIFI_SECOND_CHAN_NONE);
  if (esp_now_init() == ESP_OK) {
    esp_now_register_recv_cb(onRecv);
    esp_now_peer_info_t peer = {};
    memcpy(peer.peer_addr, BCAST, 6);
    peer.channel = PET_RADIO_CHANNEL;
    peer.ifidx = WIFI_IF_STA;
    peer.encrypt = false;
    esp_now_add_peer(&peer);
  } else {
    Serial.println("[펫] ESP-NOW 시작 실패");
  }
  { Preferences pr; pr.begin("doropet", true); String nm = pr.getString("name", ""); pr.end(); if (nm.length()) { strncpy(_name, nm.c_str(), sizeof(_name) - 1); _nameUntil = millis() + 2500; } }
  Serial.printf("[펫] %s 펫 준비 완료 · %s 모드 · 키트 %d · 무선 채널 %d\n", SPECIES_KO[_species], _mode == REAL ? "REAL" : "SIM", _kit, PET_RADIO_CHANNEL);
  {  // 화면과 표정 그림 상태를 알려 줘요 (표정이 안 나올 때 원인 찾기용)
    Wire.beginTransmission(0x3C); bool oledFound = Wire.endTransmission() == 0;
    int mine = 0, common = 0;
    for (int i = 0; i < gFaceCount; i++) { if (gFaceSpecies[i] == _species) mine++; else if (gFaceSpecies[i] < 0) common++; }
    Serial.printf("[펫] OLED %s (SDA %d, SCL %d, RES %d) · 이 펫 표정 그림 %d개, 공통 그림 %d개%s\n", oledFound ? "연결됨" : "못 찾음",
                  PET_PIN_SDA, PET_PIN_SCL, PET_PIN_OLED_RST, mine, common, mine == 0 ? " → 그림이 안 들어왔어요 (눈만 있는 기본 얼굴이 나와요)" : "");
  }
  if (_mode == SIM) Serial.println("[펫] SIM 모드: 보드에서는 바퀴와 서보가 움직이지 않아요. 실물로 움직이려면 REAL로 바꾸세요.");
  xTaskCreatePinnedToCore(serviceThunk, "pet", 6144, this, 1, nullptr, 0);
}

void Pet::onPacket(const DoroPacket& p) {
  if (p.kit != _kit) return;
  bandPitch = p.pitch;
  bandRoll = p.roll;
  bandLid = p.lid;
  bandSeen = millis();
}

void Pet::log(const char* what) {
  if (_mode == SIM) Serial.printf("[SIM] %s\n", what);
}

// ---------- 출력 ----------
void Pet::motor(int a, int b, int v) {
  v = constrain(v, -255, 255);
  if (_mode == SIM) v = 0;
  if (v >= 0) { ledcWrite(a, v); ledcWrite(b, 0); }
  else { ledcWrite(a, 0); ledcWrite(b, -v); }
}
// 바퀴는 목표 속도만 정하고, 실제 모터 출력은 백그라운드에서 조금씩 올려요 (소프트 스타트)
// 모터가 갑자기 켜지면 전류가 확 몰려서 전압이 떨어지고 보드가 꺼졌다 켜질 수 있거든요
static volatile int gTgtL = 0, gTgtR = 0;
static int gCurL = 0, gCurR = 0;
void Pet::setWheels(int l, int r) {
  ensure();
  l = constrain(l, -255, 255) * PET_MAX_SPEED / 255;
  r = constrain(r, -255, 255) * PET_MAX_SPEED / 255;
  _wheelL = l * 100 / 255;
  _wheelR = r * 100 / 255;
  gTgtL = l; gTgtR = r;
}
static int stepToward(int cur, int tgt) {
  if (tgt == 0 || (cur > 0) != (tgt > 0)) {  // 멈추거나 방향을 바꿀 때는 먼저 빠르게 줄여요
    if (abs(cur) <= PET_RAMP_STEP * 2) return (tgt == 0) ? 0 : (tgt > 0 ? min(tgt, PET_RAMP_STEP) : max(tgt, -PET_RAMP_STEP));
    return cur > 0 ? cur - PET_RAMP_STEP * 2 : cur + PET_RAMP_STEP * 2;
  }
  if (abs(tgt - cur) <= PET_RAMP_STEP) return tgt;
  return cur + (tgt > cur ? PET_RAMP_STEP : -PET_RAMP_STEP);
}
void Pet::servoDeg(int pin, int deg) {
  if (_mode == SIM || pin < 0) return;  // 핀을 -1로 두면 그 서보는 안 써요
  int us = map(constrain(deg, 0, 180), 0, 180, 500, 2400);
  ledcWrite(pin, (uint32_t)us * 16383 / 20000);
}

// ---------- 움직이기 ----------
void Pet::move(int l, int r) { setWheels(l, r); }
void Pet::stop() { setWheels(0, 0); }
void Pet::drive(int pitch, int roll) {
  ensure();
  float f = abs(pitch) < 10 ? 0 : constrain(pitch / 45.0f, -1.0f, 1.0f);
  float t = abs(roll) < 10 ? 0 : constrain(roll / 45.0f, -1.0f, 1.0f);
  // 앞뒤 기울기 = 직진·후진, 좌우 기울기 = 제자리 회전 (더 많이 기울인 쪽 하나만)
  if (fabsf(f) >= fabsf(t)) setWheels((int)(f * 230), (int)(f * 230));
  else setWheels((int)(t * PET_TURN_POWER), (int)(-t * PET_TURN_POWER));  // 제자리 회전은 바닥을 비벼야 해서 더 세게
}
void Pet::forward(int ms) { log("forward"); setWheels(200, 200); delay(ms); stop(); }
void Pet::backward(int ms) { log("backward"); setWheels(-230, -230); delay(ms); stop(); }
void Pet::left(int ms) { log("left"); setWheels(-160, 160); delay(ms); stop(); }
void Pet::right(int ms) { log("right"); setWheels(160, -160); delay(ms); stop(); }
void Pet::spin(int n) { log("spin"); setWheels(220, -220); delay(1400 * n); stop(); }

// ---------- 표현하기 ----------
static uint8_t cmdOf(const char* s) {
  if (!strcmp(s, "raise")) return CMD_RAISE;
  if (!strcmp(s, "hello")) return CMD_HELLO;
  if (!strcmp(s, "dance")) return CMD_DANCE;
  if (!strcmp(s, "sit")) return CMD_SIT;
  if (!strcmp(s, "spin")) return CMD_SPIN;
  return CMD_NONE;
}
void Pet::onCommand(const DoroName& n) {
  if (n.kit != _kit) return;
  char buf[25]; memcpy(buf, n.name, 24); buf[24] = 0;
  uint8_t c = cmdOf(buf);
  if (c) pendingCmd = c;
}
int Pet::command() {
  ensure();
  // USB로 연결돼 있으면 펫 공작소가 시리얼로도 보내요: "@C,raise"
  static String line;
  while (Serial.available()) {
    char ch = Serial.read();
    if (ch == '\n') { line.trim(); if (line.startsWith("@C,")) { uint8_t c = cmdOf(line.substring(3).c_str()); if (c) pendingCmd = c; } line = ""; }
    else if (line.length() < 40) line += ch;
  }
  uint8_t c = pendingCmd; pendingCmd = 0; return c;
}
void Pet::onName(const DoroName& n) {
  if (n.kit != _kit) return;
  char buf[25]; memcpy(buf, n.name, 24); buf[24] = 0;
  if (!buf[0]) return;
  name(buf);
  Preferences pr; pr.begin("doropet", false); pr.putString("name", _name); pr.end();
  waitingName = false;
}

void Pet::adopt() {
  ensure();
  Serial.println("[펫] 펫 등록: 웹페이지(밴드 연결)에서 이름을 지어 주세요.");
  waitingName = true;
  _face = FACE_SURPRISED;
  uint32_t t0 = millis();
  while (waitingName && millis() - t0 < 60000) delay(50);  // 최대 1분 기다림
  if (waitingName) { waitingName = false; Serial.println("[펫] 이름을 받지 못했어요."); return; }
  _face = FACE_HAPPY;
}

void Pet::name(const char* n) {
  ensure();
  strncpy(_name, n, sizeof(_name) - 1);
  _nameUntil = millis() + 2500;
  Serial.printf("[펫] 이름: %s\n", _name);
}
void Pet::face(const char* f) {
  ensure();
  static const char* names[] = {"normal", "happy", "sad", "surprised", "sleepy", "love", "angry"};
  for (int i = 0; i < 7; i++) if (!strcmp(f, names[i])) { _face = (PetFace)i; _customFace = -1; return; }
  int k = findFace(f);
  if (k >= 0) { _customFace = k; _face = FACE_CUSTOM; return; }
  Serial.printf("[펫] '%s' 표정은 없어요. 기본 표정(normal, happy, sad, surprised, sleepy, love, angry)이나 펫 공작소에서 그린 표정 이름을 써요.\n", f);
}
void Pet::wag(int n) { ensure(); log("wag"); _wagUntil = millis() + n * 320; delay(n * 320); }
void Pet::hello() { _face = FACE_HAPPY; wave(2); wag(2); }
void Pet::dance() { _face = FACE_HAPPY; for (int i = 0; i < 2; i++) { arms(150, 30); left(220); arms(30, 150); right(220); } arms(0, 0); spin(1); flap(2); wag(3); }

// ---------- 팔 ----------
void Pet::leftArm(int a) {
  ensure();
  _armL = constrain(a, 0, 180);
  servoDeg(PET_PIN_ARM_L, PET_ARM_L_REVERSE ? 180 - _armL : _armL);
}
void Pet::rightArm(int a) {
  ensure();
  _armR = constrain(a, 0, 180);
  servoDeg(PET_PIN_ARM_R, PET_ARM_R_REVERSE ? 180 - _armR : _armR);
}
void Pet::arms(int l, int r) { leftArm(l); rightArm(r); }
void Pet::tail(int a) { ensure(); _tail = constrain(a, 0, 180); }
void Pet::raise() { log("raise"); _face = FACE_HAPPY; arms(170, 170); delay(900); arms(0, 0); delay(200); }
void Pet::flap(int n) { log("flap"); for (int i = 0; i < n; i++) { arms(110, 110); delay(180); arms(20, 20); delay(180); } arms(0, 0); }
void Pet::wave(int n) { log("wave"); for (int i = 0; i < n; i++) { rightArm(170); delay(220); rightArm(110); delay(220); } rightArm(0); delay(150); }
void Pet::hug() { log("hug"); _face = FACE_LOVE; arms(90, 90); delay(1200); arms(0, 0); }
void Pet::sit() { ensure(); stop(); arms(0, 0); _sitting = true; delay(1400); _sitting = false; }

// ---------- 감지하기 ----------
// 안에서는 '카드 번호 + 1'로 기억해요 (0 = 카드 없음)
int Pet::card() { ensure(); uint8_t c = _freshCard; _freshCard = 0; return c ? (int)c : CARD_NONE; }
bool Pet::touched() { ensure(); return _pressure > 300; }
int Pet::pressure() { ensure(); return _pressure; }

// ---------- 돌보기 ----------
void Pet::eat(const char* food) {
  ensure();
  if (strcmp(food, "fish") && strcmp(food, "banana") && strcmp(food, "meat") && strcmp(food, "snack")) {
    Serial.printf("[펫] '%s' 먹이는 없어요. fish, banana, meat, snack 중에서 골라요.\n", food);
    return;
  }
  if (!strcmp(food, FAV[_species])) { feed(40); addMood(15); hug(); wag(3); }
  else if (!strcmp(food, "snack")) { feed(15); addMood(5); _face = FACE_HAPPY; wag(1); }
  else { feed(3); _face = FACE_SAD; left(150); right(300); left(150); }
}
int Pet::mood() { return (int)_mood; }
int Pet::hunger() { return (int)_hunger; }
void Pet::addMood(int n) { _mood = constrain(_mood + n, 0.0f, 100.0f); }
void Pet::feed(int n) { _hunger = constrain(_hunger - n, 0.0f, 100.0f); }

// ---------- 백그라운드 작업 (20ms마다) ----------
void Pet::serviceTask() {
  uint32_t lastHusky = 0, lastDraw = 0, lastSend = 0, lastStat = millis(), lastDiag = millis();
  for (;;) {
    uint32_t now = millis();
    {  // 압력: 5번 읽어 가운데 값을 쓰고, 부드럽게 따라가요 (튀는 잡음 값 걸러내기)
      int v[5];
      for (int i = 0; i < 5; i++) v[i] = analogRead(PET_PIN_FSR);
      for (int i = 1; i < 5; i++) for (int j = i; j > 0 && v[j] < v[j - 1]; j--) { int t = v[j]; v[j] = v[j - 1]; v[j - 1] = t; }
      static float fp = 0;
      fp += (v[2] - fp) * 0.4f;
      _pressure = fp < 40 ? 0 : (int)fp;
    }
    // 바퀴 소프트 스타트
    int nl = stepToward(gCurL, gTgtL), nr = stepToward(gCurR, gTgtR);
    if (nl != gCurL || nr != gCurR) {
      gCurL = nl; gCurR = nr;
      int m1 = PET_MOTOR_SWAP ? gCurR : gCurL;   // M1에 보낼 값
      int m2 = PET_MOTOR_SWAP ? gCurL : gCurR;   // M2에 보낼 값
      motor(PET_PIN_M1A, PET_PIN_M1B, PET_MOTOR_L_REVERSE ? -m1 : m1);
      motor(PET_PIN_M2A, PET_PIN_M2B, PET_MOTOR_R_REVERSE ? -m2 : m2);
    }
    // 꼬리
    if (now < _wagUntil) servoDeg(PET_PIN_TAIL, 90 + (int)(40 * sin(now / 55.0)));
    else servoDeg(PET_PIN_TAIL, _sitting ? 60 : _tail);
    // 카드: 새로 보인 카드만 한 번 알려 줌
    if (huskyOk && now - lastHusky > 100) {
      lastHusky = now;
      uint8_t id = 0;
      if (husky.request() && husky.available()) { HUSKYLENSResult r = husky.read(); int n = (int)r.ID - PET_HL_ID_OFFSET; if (r.ID > 0 && n >= 1 && n < 255) id = n; }   // id = 카드 번호 (0 = 없음)
      if (id) {
        if (id != _seenCard || now - _lastCardMs > 800) _freshCard = id;
        _seenCard = id;
        _lastCardMs = now;
      } else if (now - _lastCardMs > 800) {
        _seenCard = 0;
      }
    }
    // 기분과 배고픔
    if (now - lastStat >= 1000) {
      lastStat = now;
      _hunger = min(100.0f, _hunger + 0.6f);
      if (_hunger > 80) _mood = max(0.0f, _mood - 0.6f);
    }
    if (_pressure > 300 && _pressure < 3000) _mood = min(100.0f, _mood + 0.06f);
    if (now - lastDiag > 4000) {
      lastDiag = now;
      if ((int32_t)(millis() - bandSeen) > 1000) {
        if (gRxOtherKit) Serial.printf("[펫] 밴드 신호는 오는데 키트 번호가 달라요: 밴드 %d번, 펫 %d번. 같은 번호로 맞춰 주세요.\n", gOtherKit, _kit);
        else if (gRxBadSize) Serial.println("[펫] 밴드 신호는 오는데 버전이 달라요. 밴드와 펫을 같은 버전으로 다시 올려 주세요.");
        else Serial.printf("[펫] 밴드 신호가 안 들어와요 (4초 동안 받은 무선 신호 %u개, 그중 밴드 %u개). 밴드 전원, 밴드 펌웨어를 확인해 주세요.\n", (unsigned)gRxAll, (unsigned)gRxBand);
        gRxOtherKit = 0; gRxBadSize = 0;
      }
      gRxAll = 0; gRxBand = 0;
    }
    if (now - lastDraw > 80) { lastDraw = now; drawFace(now); }
    if (now - lastSend > 50) { lastSend = now; sendStatus(); }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

void Pet::sendStatus() {
  DoroPacket p = {};
  p.magic = 'D'; p.type = 2; p.kit = _kit;
  p.card = _seenCard;
  p.pressure = _pressure;
  p.mood = (uint8_t)_mood;
  p.hunger = (uint8_t)_hunger;
  p.face = _face;
  p.flags = waitingName ? 1 : 0;
  // SIM 모드에서는 실물 바퀴·서보가 안 움직이니까 0으로 알려요 (화면 속 펫도 실물처럼 가만히)
  bool real = _mode == REAL;
  p.wheelL = real ? _wheelL : 0;
  p.wheelR = real ? _wheelR : 0;
  p.species = (uint8_t)_species;
  p.armL = real ? _armL : 0;
  p.armR = real ? _armR : 0;
  uint32_t now = millis();
  p.pose = (real && now < _wagUntil ? 1 : 0) | (_sitting ? 2 : 0);
  if (_face == FACE_CUSTOM && _customFace >= 0) strncpy(p.faceName, gFaceName[_customFace], sizeof(p.faceName) - 1);
  esp_now_send(BCAST, (uint8_t*)&p, sizeof(p));
#if PET_SERIAL_TWIN
  // USB로 연결돼 있으면 펫 공작소가 이 줄을 읽어 화면 속 펫을 맞춰요 (시리얼 창에는 안 보여요)
  static uint32_t lastTwin = 0;
  if (now - lastTwin >= 150) {
    lastTwin = now;
    Serial.printf("@T,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%s\n", p.species, p.wheelL, p.wheelR, p.face, p.mood, p.hunger,
                  p.pressure, p.card, p.armL, p.armR, p.pose, p.faceName);
  }
#endif
}

// ---------- OLED 얼굴 ----------
static void heart(int x, int y) { oled.drawDisc(x - 4, y - 2, 4); oled.drawDisc(x + 4, y - 2, 4); oled.drawTriangle(x - 8, y, x + 8, y, x, y + 9); }

void Pet::drawFace(uint32_t now) {
  oled.clearBuffer();
  if (now < _nameUntil) {
    oled.setFont(u8g2_font_unifont_t_korean2);  // 한글 이름 표시
    int w = oled.getUTF8Width(_name);
    oled.drawUTF8((128 - w) / 2, 40, _name);
    oled.sendBuffer();
    return;
  }
  // 그린 그림이 있으면 그림으로: 직접 고른 그린 표정, 또는 기본 표정 이름으로 그린 그림
  int k = (_face == FACE_CUSTOM) ? _customFace : findFace(BASE_FACE_NAMES[_face]);
  if (k >= 0 && k < gFaceCount) {
    oled.drawXBMP(0, 0, 128, 64, gFaceBits[k]);
    if (xSemaphoreTake(lock, pdMS_TO_TICKS(30))) { oled.sendBuffer(); xSemaphoreGive(lock); }
    return;
  }
  const int ex[2] = {38, 90};
  const int ey = 30 + (_sitting ? 4 : 0);
  bool blink = (_face == FACE_NORMAL || _face == FACE_HAPPY) && (now % 3600) < 140;
  for (int i = 0; i < 2; i++) {
    int x = ex[i], s = i ? 1 : -1;
    if (blink) { oled.drawBox(x - 10, ey, 20, 3); continue; }
    switch (_face) {
      case FACE_HAPPY: oled.drawCircle(x, ey + 6, 10, U8G2_DRAW_UPPER_LEFT | U8G2_DRAW_UPPER_RIGHT); oled.drawCircle(x, ey + 6, 9, U8G2_DRAW_UPPER_LEFT | U8G2_DRAW_UPPER_RIGHT); break;
      case FACE_SAD: oled.drawLine(x - 10, ey - 8 + (s > 0 ? 4 : 0), x + 10, ey - 8 + (s > 0 ? 0 : 4)); oled.drawRBox(x - 5, ey - 2, 10, 14, 4); break;
      case FACE_SURPRISED: oled.drawCircle(x, ey + 2, 11); oled.drawCircle(x, ey + 2, 10); break;
      case FACE_SLEEPY: oled.drawBox(x - 10, ey + 2, 20, 3); break;
      case FACE_LOVE: heart(x, ey); break;
      case FACE_ANGRY: oled.drawLine(x - 10 * s, ey - 10, x + 6 * s, ey - 4); oled.drawLine(x - 10 * s, ey - 9, x + 6 * s, ey - 3); oled.drawRBox(x - 5, ey - 1, 10, 13, 4); break;
      default: oled.drawRBox(x - 7, ey - 9, 14, 22, 6);
    }
  }
  // 그림이 없는 기본 표정은 눈만 있는 임시 얼굴 (코와 입은 펫 공작소에서 직접 그려요)
  if (xSemaphoreTake(lock, pdMS_TO_TICKS(30))) { oled.sendBuffer(); xSemaphoreGive(lock); }
}
