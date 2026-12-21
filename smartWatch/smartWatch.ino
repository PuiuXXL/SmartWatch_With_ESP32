#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>

#define TFT_CS  10
#define TFT_DC  9
#define TFT_RST 14
#define TFT_SCL 12
#define TFT_SDA 11

Adafruit_GC9A01A display(TFT_CS, TFT_DC, TFT_RST);

void setup() {
    // Initializare comunicatie SPI
    SPI.begin(TFT_SCL, -1, TFT_SDA, TFT_CS);

    // Initializare display
    display.begin();

    // Testare culori
    display.fillScreen(GC9A01A_RED);
    delay(1000);

    display.fillScreen(GC9A01A_GREEN);
    delay(1000);

    display.fillScreen(GC9A01A_BLUE);
    delay(1000);

    // Afisare text
    display.fillScreen(GC9A01A_BLACK);
    display.setTextColor(GC9A01A_WHITE);
    display.setTextSize(2);
    display.setCursor(48, 110);
    display.print("Hello World!");
}

void loop() {
}