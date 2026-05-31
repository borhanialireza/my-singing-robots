#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>

#define BUZZER  12
#define LED_R   25
#define LED_G   26
#define LED_B   27

struct Message {
  int state[4];
  int beat;
  int bpm;
  int pitch;
};

void setLED(bool on) {
  digitalWrite(LED_R, LOW);
  digitalWrite(LED_G, LOW);
  digitalWrite(LED_B, on ? HIGH : LOW);
}

void onReceive(const uint8_t *mac, const uint8_t *data, int len) {
  Message msg;
  memcpy(&msg, data, sizeof(msg));
  if (msg.state[msg.beat] == 1) {
    int freq = map(msg.pitch, 0, 100, 200, 2000);
    tone(BUZZER, freq, 100);
    setLED(true);
    delay(100);
    setLED(false);
  } else {
    noTone(BUZZER);
    setLED(false);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER, OUTPUT);
  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);
  setLED(false);
  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_register_recv_cb(onReceive);
}

void loop() {}