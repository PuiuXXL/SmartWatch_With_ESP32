#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>
#include <WiFi.h>

#define TFT_CS  10
#define TFT_DC  9
#define TFT_RST 14
#define TFT_SCL 12
#define TFT_SDA 11

Adafruit_GC9A01A display(TFT_CS, TFT_DC, TFT_RST);

void setup() {
    initDisplay();
    initClock();
    initWiFi();
    //showMemoryInfo();
}

void loop() {
    actualizareCeas();
    handleClient();
}