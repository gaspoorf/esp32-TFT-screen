#include <Arduino.h>
#include <TFT_eSPI.h>
#include "soc/rtc_cntl_reg.h"




TFT_eSPI tft = TFT_eSPI();

#define PING_BG     TFT_BLACK
#define PING_CYAN   0x07FF
#define PING_DIM    0x03EF
#define PING_WHITE  TFT_WHITE
#define PING_RED    TFT_RED
#define PING_YELLOW TFT_YELLOW

String input = "";

void clearFace() {
  tft.fillScreen(PING_BG);
}

void drawText(const char* text, int x, int y, uint16_t color, int size = 2) {
  tft.setTextColor(color);
  tft.setTextSize(size);
  tft.setCursor(x, y);
  tft.print(text);
}

void drawSlotMouth() {
  tft.drawRoundRect(82, 174, 76, 8, 3, PING_DIM);
  tft.drawLine(90, 178, 150, 178, PING_CYAN);
}

void drawSleep() {
  clearFace();
  drawText("z", 158, 38, PING_DIM, 2);
  drawText("Z", 178, 20, PING_CYAN, 2);

  tft.fillRoundRect(55, 105, 45, 8, 4, PING_CYAN);
  tft.fillRoundRect(140, 105, 45, 8, 4, PING_CYAN);

  drawSlotMouth();
  drawText("SLEEP", 72, 208, PING_DIM, 2);
}

void drawWake() {
  clearFace();

  tft.fillRoundRect(58, 92, 38, 38, 10, PING_CYAN);
  tft.fillCircle(77, 111, 8, PING_BG);

  tft.fillRoundRect(140, 110, 45, 8, 4, PING_CYAN);

  drawSlotMouth();
  drawText("WAKE", 82, 208, PING_DIM, 2);
}

void drawHappy() {
  clearFace();

  tft.drawLine(55, 120, 75, 95, PING_CYAN);
  tft.drawLine(75, 95, 98, 120, PING_CYAN);
  tft.drawLine(142, 120, 162, 95, PING_CYAN);
  tft.drawLine(162, 95, 185, 120, PING_CYAN);

  tft.drawLine(55, 121, 75, 96, PING_CYAN);
  tft.drawLine(75, 96, 98, 121, PING_CYAN);
  tft.drawLine(142, 121, 162, 96, PING_CYAN);
  tft.drawLine(162, 96, 185, 121, PING_CYAN);

  drawSlotMouth();
  drawText("HAPPY", 78, 208, PING_CYAN, 2);
}

void drawExcited() {
  clearFace();

  drawText("*", 36, 48, PING_YELLOW, 2);
  drawText("*", 194, 62, PING_YELLOW, 2);
  drawText("+", 108, 34, PING_CYAN, 2);

  tft.fillRoundRect(52, 82, 48, 48, 10, PING_CYAN);
  tft.fillRoundRect(140, 82, 48, 48, 10, PING_CYAN);

  tft.fillCircle(76, 106, 9, PING_BG);
  tft.fillCircle(164, 106, 9, PING_BG);

  tft.drawRoundRect(84, 165, 72, 22, 8, PING_CYAN);
  tft.drawLine(95, 178, 145, 178, PING_CYAN);

  drawText("PING!", 78, 208, PING_CYAN, 2);
}

void drawLove() {
  clearFace();

  drawText("<3", 58, 90, PING_CYAN, 4);
  drawText("<3", 138, 90, PING_CYAN, 4);

  drawSlotMouth();
  drawText("LOVE", 86, 208, PING_DIM, 2);
}

void drawError() {
  clearFace();

  tft.drawLine(55, 90, 100, 135, PING_RED);
  tft.drawLine(100, 90, 55, 135, PING_RED);
  tft.drawLine(140, 90, 185, 135, PING_RED);
  tft.drawLine(185, 90, 140, 135, PING_RED);

  tft.drawLine(56, 90, 101, 135, PING_RED);
  tft.drawLine(101, 90, 56, 135, PING_RED);
  tft.drawLine(141, 90, 186, 135, PING_RED);
  tft.drawLine(186, 90, 141, 135, PING_RED);

  drawSlotMouth();
  drawText("ERROR", 76, 208, PING_RED, 2);
}

void drawLoading() {
  clearFace();

  tft.fillRoundRect(58, 95, 42, 32, 8, PING_CYAN);
  tft.fillRoundRect(140, 95, 42, 32, 8, PING_CYAN);

  drawSlotMouth();

  drawText("LOAD", 74, 208, PING_DIM, 2);

  tft.drawRect(55, 145, 130, 12, PING_DIM);
  tft.fillRect(58, 148, 70, 6, PING_CYAN);
}

void showFace(String status) {
  status.trim();
  status.replace("\r", "");
  status.toLowerCase();

  Serial.print("Received: ");
  Serial.println(status);

  if (status == "sleep") {
    drawSleep();
  } else if (status == "wake") {
    drawWake();
  } else if (status == "happy") {
    drawHappy();
  } else if (status == "excited") {
    drawExcited();
  } else if (status == "love") {
    drawLove();
  } else if (status == "error") {
    drawError();
  } else if (status == "loading") {
    drawLoading();
  } else {
    drawError();
  }
}

void setup() {
  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0);

  Serial.begin(115200);
  delay(1000);

  Serial.println("BOOT");


  Serial.println("Init TFT...");
  tft.init();
  delay(500);

  tft.setRotation(0);
  delay(200);

  tft.writecommand(0x20);
  delay(200);

  tft.fillScreen(TFT_BLACK);

  drawText("PING", 68, 95, PING_CYAN, 4);

  delay(1500);

  drawSleep();

  Serial.println("READY");
}

void loop() {

  if (Serial.available()) {
    Serial.println("DATA RECEIVED");
  }

  while (Serial.available() > 0) {
    char c = Serial.read();

    if (c == '\n') {
      showFace(input);
      input = "";
    } else {
      input += c;
    }
  }
}