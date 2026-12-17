// DoroPet: 아기 정령을 부탁해! 펫 로봇 라이브러리 (DORO 보드 / ESP32)
// 학생 코드는 Pet 객체를 만들고 함수만 부릅니다.
//   Pet pet(LION, REAL);
//   void loop() { pet.drive(band.pitch(), band.roll()); if (pet.card() == CARD_HAPPY) pet.face("happy"); }
#pragma once
#include <Arduino.h>

// ---- 핀 배치 (DORO 보드 v1.3 회로도 기준, 보드가 바뀌면 여기만 고칩니다) ----
// 보드에 이미 연결된 핀
#define PET_PIN_M1A 18   // 왼쪽 바퀴 (DRV8833, 보드 안에서 연결) - 실물 키트에 맞춘 값
#define PET_PIN_M1B 4
#define PET_PIN_M2A 27   // 오른쪽 바퀴 (DRV8833, 보드 안에서 연결)
#define PET_PIN_M2B 26
#define PET_PIN_SDA 21   // OLED 핀 헤더 SDA (2.42" OLED SSD1309)
#define PET_PIN_SCL 22   // OLED 핀 헤더 SCL
#ifndef PET_PIN_OLED_RST
#define PET_PIN_OLED_RST 23  // OLED RES (켤 때마다 리셋 신호를 줘요. 3.3V에 바로 꽂았으면 -1)
#endif
#define PET_PIN_HL_RX 5  // ESP32가 받는 핀 <- HuskyLens T(초록)
#define PET_PIN_HL_TX 15 // ESP32가 보내는 핀 -> HuskyLens R(파랑)
// 오른쪽 DIGITAL/ANALOG 핀 헤더에 꽂는 부품
#define PET_PIN_ARM_L 14 // SG90 왼팔
#define PET_PIN_ARM_R 25 // SG90 오른팔
#define PET_PIN_TAIL 13  // SG90 꼬리
#define PET_PIN_FSR 33   // 머리 압력센서 (아날로그 입력, 무선 사용 중에도 읽힘)
#define PET_PIN_SERVO PET_PIN_TAIL  // 예전 이름 호환
// 바퀴가 반대로 돌면 1로 바꿔요 (모터 선 두 가닥을 바꿔 꽂는 것과 같아요)
#define PET_MOTOR_L_REVERSE 1  // 왼쪽 바퀴 (M1)
#define PET_MOTOR_R_REVERSE 1  // 오른쪽 바퀴 (M2)
// 우리 키트는 바퀴 선이 좌우 바뀌어 꽂혀 있어요 (M1 = 실제 오른쪽 바퀴). 1이면 왼쪽·오른쪽 명령을 서로 바꿔 보내요
#define PET_MOTOR_SWAP 1
// 밴드로 운전할 때 제자리 회전 세기 (0~255). 끝까지 기울였을 때 값이에요. 직진은 230
#define PET_TURN_POWER 255
// 서보를 반대 방향으로 달았으면 1로 바꿔요 (오른팔은 보통 거울처럼 달아서 1)
#define PET_ARM_L_REVERSE 1
#define PET_ARM_R_REVERSE 0

// 펫과 밴드가 같은 무선 채널을 써야 ESP-NOW로 통신돼요 (1~13, 두 보드가 같은 값)
#define PET_RADIO_CHANNEL 1

enum PetSpecies { PENGUIN = 0, MONKEY = 1, LION = 2 };
enum PetMode { SIM = 0, REAL = 1 };

// 문양 카드 13종 (AprilTag 36h11, 2026-12-13부터 카드 번호 1~13). 카드가 안 보이면 CARD_NONE(-1)
// 1~6 얼굴 연습 카드, 7~13 말 카드 (로봇이 몸짓으로 동물에게 전하는 말), 14번부터 학생이 만드는 카드
// HuskyLens에 1번(happy)부터 순서대로 학습시키면 HuskyLens ID = 카드 번호가 돼요
enum PetCard {
  CARD_NONE = -1,
  CARD_HAPPY = 1, CARD_SAD = 2, CARD_SURPRISED = 3, CARD_SLEEPY = 4, CARD_LOVE = 5, CARD_ANGRY = 6,  // 얼굴
  CARD_HELLO = 7,    // 안녕
  CARD_WELCOME = 8,  // 반가워
  CARD_PLAY = 9,     // 놀자
  CARD_EXCITED = 10, // 신난다
  CARD_FOOD = 11,    // 먹이
  CARD_WAIT = 12,    // 기다려
  CARD_OKAY = 13     // 괜찮아
};
// HuskyLens가 알려 주는 ID와 카드 번호의 차이. 1번 카드부터 순서대로 학습시켰으면 0 (ID = 카드 번호)
#ifndef PET_HL_ID_OFFSET
#define PET_HL_ID_OFFSET 0
#endif

// 펫 공작소(앱)의 명령 버튼으로 보내는 명령: 밴드 블루투스 → 밴드 → 펫
enum PetCommand { CMD_NONE = 0, CMD_RAISE = 1, CMD_HELLO = 2, CMD_DANCE = 3, CMD_SIT = 4, CMD_SPIN = 5 };

enum PetFace { FACE_NORMAL, FACE_HAPPY, FACE_SAD, FACE_SURPRISED, FACE_SLEEPY, FACE_LOVE, FACE_ANGRY, FACE_CUSTOM };

// 펫 공작소 '표정 만들기'에서 그린 표정 (128x64 흑백 그림, XBM 형식 1024바이트)
// 펫 공작소가 컴파일할 때 아래처럼 자동으로 붙여 줘요. 직접 쓸 필요는 없어요.
//   static const uint8_t PETFACE_0[1024] = {...};
//   static PetFaceReg _petface_0("happy", PETFACE_0, PENGUIN);  // 펭귄 전용 기쁨 표정
//   static PetFaceReg _petface_1("윙크", PETFACE_1);             // 모든 동물 공통
// 기본 표정 이름(happy 등)으로 그린 그림이 있으면, 라이브러리가 알아서 바꾸는 표정도 그 그림으로 나와요.
// 그림이 없는 기본 표정은 눈만 있는 임시 얼굴로 보여요.
#define PET_MAX_FACES 40
struct PetFaceReg { PetFaceReg(const char* name, const uint8_t* bits, int species = -1); };

// ESP-NOW 패킷 (밴드 <-> 펫), 두 펌웨어가 같은 구조를 씁니다
struct __attribute__((packed)) DoroPacket {
  uint8_t magic;    // 'D'
  uint8_t type;     // 1: 밴드->펫, 2: 펫->밴드
  uint8_t kit;      // 키트 번호 (같은 번호끼리만 통신)
  int8_t pitch;     // 밴드 앞뒤 기울기
  int8_t roll;      // 밴드 좌우 기울기
  uint8_t lid;      // 카드함 뚜껑 열림
  uint8_t card;     // 펫이 본 카드 번호
  uint16_t pressure;// 머리 압력
  uint8_t mood;
  uint8_t hunger;
  uint8_t face;
  uint8_t flags;    // bit0: 펫이 이름을 기다리는 중
  int8_t wheelL;    // 펫이 지금 돌리는 왼쪽 바퀴 (-100~100), 화면 속 펫이 따라 움직여요
  int8_t wheelR;    // 오른쪽 바퀴
  // ↓ 디지털 트윈: 화면 속 펫이 실물 펫과 똑같이 보이게 하는 값
  uint8_t species;  // 0 펭귄, 1 원숭이, 2 사자
  uint8_t armL;     // 왼팔 각도 (0~180)
  uint8_t armR;     // 오른팔 각도
  uint8_t pose;     // bit0: 꼬리 흔드는 중, bit1: 앉아 있음
  char faceName[20];// 직접 그린 표정 이름 (기본 표정이면 빈 칸)
};
#ifndef PET_SERIAL_TWIN
#define PET_SERIAL_TWIN 1  // 1이면 USB 시리얼로도 펫 상태(@T,...)를 보내요. 펫 공작소가 읽고 화면에서는 숨겨요
#endif

// 웹페이지 -> 밴드 -> 펫 이름 전달
struct __attribute__((packed)) DoroName {
  uint8_t magic;    // 'D'
  uint8_t type;     // 3
  uint8_t kit;
  char name[24];    // UTF-8 (한글 7자까지)
};

class Band {
 public:
  int pitch();
  int roll();
  bool lidOpen();
  bool connected();  // 최근 0.5초 안에 밴드 신호를 받았는지
};
extern Band band;

class Pet {
 public:
  Pet(PetSpecies species = LION, PetMode mode = REAL, uint8_t kit = 1);

  // 기본
  void name(const char* n);
  void begin();  // 처음 함수를 부를 때 자동으로 실행됩니다

  // 움직이기
  void move(int left, int right);  // -255 ~ 255
  void drive(int pitch, int roll);
  void stop();
  void forward(int ms = 1000);
  void backward(int ms = 1000);
  void left(int ms = 500);
  void right(int ms = 500);
  void spin(int n = 1);

  // 표현하기
  void face(const char* f);
  void wag(int n = 3);
  void hello();
  void dance();
  void sit();
  // 팔 (0 = 내림, 180 = 번쩍 올림)
  void leftArm(int angle);
  void rightArm(int angle);
  void arms(int left, int right);
  void tail(int angle);  // 꼬리 각도 (90 = 가운데, 60/120 = 양쪽)
  void raise();          // 만세
  void flap(int n = 3);  // 양팔 파닥파닥
  void wave(int n = 2);  // 한 팔로 인사
  void hug();            // 두 팔로 안기
  void adopt();  // 펫 입양(등록): 웹페이지에서 이름을 받아 펫이 기억해요
  const char* getName() { return _name; }
  uint8_t kit() { return _kit; }

  // 감지하기
  int card();     // 새로 본 카드 번호 1~13, 학생 카드 14~ (카드 한 장에 한 번만). 없으면 CARD_NONE(-1)
  int command();  // 앱에서 보낸 명령 (CMD_RAISE 만세, CMD_HELLO 인사 ...). 한 번 읽으면 0으로 돌아가요
  bool touched();
  int pressure();

  // 돌보기
  void eat(const char* food);
  int mood();
  int hunger();
  void addMood(int n);
  void feed(int n);

  // 라이브러리 내부용
  static Pet* instance;
  static bool addFace(const char* name, const uint8_t* bits, int species = -1);
  int findFace(const char* name);
  void ensure();
  void serviceTask();
  void onPacket(const DoroPacket& p);
  volatile int8_t bandPitch = 0, bandRoll = 0;
  volatile bool bandLid = false;
  volatile uint32_t bandSeen = 0;
  void onName(const DoroName& n);
  void onCommand(const DoroName& n);
  volatile uint8_t pendingCmd = 0;
  volatile bool waitingName = false;

 private:
  PetSpecies _species;
  PetMode _mode;
  uint8_t _kit;
  bool _started = false;
  char _name[24] = "";
  uint32_t _nameUntil = 0;
  volatile PetFace _face = FACE_NORMAL;
  volatile int _customFace = -1;
  volatile int _wheelL = 0, _wheelR = 0;
  volatile uint32_t _wagUntil = 0;
  volatile bool _sitting = false;
  volatile float _mood = 60, _hunger = 40;
  volatile int _pressure = 0;
  volatile uint8_t _seenCard = 0, _freshCard = 0;
  uint32_t _lastCardMs = 0;
  void motor(int a, int b, int v);
  void setWheels(int l, int r);
  void servoDeg(int pin, int deg);
  volatile int _armL = 0, _armR = 0;
  volatile int _tail = 90;
  void drawFace(uint32_t now);
  void sendStatus();
  void log(const char* what);
};
