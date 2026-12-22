void initDisplay(){
  SPI.begin(TFT_SCL, -1, TFT_SDA, TFT_CS);

  display.begin();
  display.fillScreen(GC9A01A_BLACK);
}

void showMemoryInfo() {
    display.setTextColor(GC9A01A_WHITE);
    display.setTextSize(2);

    display.setCursor(30, 70);
    display.print("ESP32-S3");

    display.setCursor(30, 110);
    display.print("Flash: ");
    display.print(ESP.getFlashChipSize() / 1048576.0, 1);
    display.print(" MB");

    display.setCursor(30, 140);
    display.print("PSRAM: ");
    display.print(ESP.getPsramSize() / 1048576.0, 1);
    display.print(" MB");
}