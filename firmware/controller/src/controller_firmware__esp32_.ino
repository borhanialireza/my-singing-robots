#include <Arduino.h>
#include <ESP32Encoder.h>
#include <esp_now.h>
#include <WiFi.h>

#define BPM_CLK 22
#define BPM_DT  21
#define PIT_CLK 25
#define PIT_DT  26

const int STATE_PINS[4] = {4, 5, 18, 19};
const int ROBOT_PINS[4] = {12, 13, 14, 27};

uint8_t robotMACs[4][6] = {
  {0xB0, 0xCB, 0xD8, 0xCC, 0xF8, 0x74},  // Robot 1
  {0xD4, 0xE9, 0xF4, 0xEE, 0xA6, 0xEC},  // Robot 2
  {0xD4, 0xE9, 0xF4, 0xEE, 0x43, 0x28},  // Robot 3
  {0xD4, 0xE9, 0xF4, 0xEE, 0x3D, 0x8C},  // Robot 4
};

struct Message {
  int state[4];
  int beat;
  int bpm;
  int pitch;
};

int robots[4][4] = {{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0}};
int pitches[4] = {50, 50, 50, 50};
int currentRobot = 0;
bool lastStateBtn[4] = {HIGH,HIGH,HIGH,HIGH};
bool lastRobotBtn[4]  = {HIGH,HIGH,HIGH,HIGH};

ESP32Encoder bpmEncoder;
ESP32Encoder pitEncoder;
int bpm = 120;
long lastBpmRaw = 0, lastPitRaw = 0;
int currentBeat = 0;
unsigned long lastBeatTime = 0;

long clamp(long val, long lo, long hi) {
  return val < lo ? lo : val > hi ? hi : val;
}

void sendBeat() {
  for (int r = 0; r < 4; r++) {
    Message msg;
    memcpy(msg.state, robots[r], sizeof(robots[r]));
    msg.beat = currentBeat; msg.bpm = bpm; msg.pitch = pitches[r];
    esp_now_send(robotMACs[r], (uint8_t*)&msg, sizeof(msg));
  }
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  esp_now_init();
  for (int r = 0; r < 4; r++) {
    esp_now_peer_info_t peer = {};
    memcpy(peer.peer_addr, robotMACs[r], 6);
    peer.channel = 0; peer.encrypt = false;
    esp_now_add_peer(&peer);
  }
  bpmEncoder.attachFullQuad(BPM_DT, BPM_CLK);
  pitEncoder.attachFullQuad(PIT_DT, PIT_CLK);
  for (int i = 0; i < 4; i++) {
    pinMode(STATE_PINS[i], INPUT_PULLUP);
    pinMode(ROBOT_PINS[i], INPUT_PULLUP);
  }
}

void loop() {
  long bpmRaw = bpmEncoder.getCount();
  if (bpmRaw != lastBpmRaw) {
    bpm += (bpmRaw > lastBpmRaw) ? 1 : -1;
    lastBpmRaw = bpmRaw;
    bpm = clamp(bpm, 40, 200);
  }
  long pitRaw = pitEncoder.getCount();
  if (pitRaw != lastPitRaw) {
    pitches[currentRobot] += (pitRaw > lastPitRaw) ? 1 : -1;
    lastPitRaw = pitRaw;
    pitches[currentRobot] = clamp(pitches[currentRobot], 0, 100);
  }
  if (millis() - lastBeatTime >= (unsigned long)(60000 / bpm)) {
    lastBeatTime = millis();
    currentBeat = (currentBeat + 1) % 4;
    sendBeat();
  }
  for (int i = 0; i < 4; i++) {
    bool r = digitalRead(ROBOT_PINS[i]);
    if (r == LOW && lastRobotBtn[i] == HIGH) currentRobot = i;
    lastRobotBtn[i] = r;
    bool s = digitalRead(STATE_PINS[i]);
    if (s == LOW && lastStateBtn[i] == HIGH) {
      robots[currentRobot][i] ^= 1;
      sendBeat();
    }
    lastStateBtn[i] = s;
  }
  delay(5);
}