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

void afisareConectare() {
    display.setTextColor(GC9A01A_WHITE);
    display.setTextSize(2);

    display.setCursor(60, 40);
    display.print("SmartWatch");

    display.setTextSize(1);

    display.setCursor(48, 80);
    display.print("Conecteaza-te la WiFi");

    display.setCursor(48, 100);
    display.print("Retea: ");
    display.print(SSID);

    display.setCursor(48, 120);
    display.print("Parola: ");
    display.print(PASS);

    display.setCursor(48, 145);
    display.print("Deschide in browser:");

    display.setCursor(60, 160);
    display.print("http://");
    display.print(WiFi.softAPIP().toString());

    display.setTextColor(GC9A01A_YELLOW);
    display.setCursor(48, 185);
    display.print("Astept conectarea...");
}