bool cronometruPornit = false;

unsigned long timpPornire = 0;
unsigned long timpAcumulat = 0;

void startStopwatch() {
    if (!cronometruPornit) {
        timpPornire = millis();
        cronometruPornit = true;
    }
}

void stopStopwatch() {
    if (cronometruPornit) {
        timpAcumulat += millis() - timpPornire;
        cronometruPornit = false;
    }
}

void resetStopwatch() {
    timpAcumulat = 0;
    timpPornire = 0;
    cronometruPornit = false;
}

unsigned long getStopwatchTime() {
    if (cronometruPornit) {
        return timpAcumulat + millis() - timpPornire;
    }

    return timpAcumulat;
}

void displayStopwatch(bool modSchimbat) {
    unsigned long timp = getStopwatchTime();

    unsigned long ore = timp / 3600000;
    unsigned long minute = (timp / 60000) % 60;
    unsigned long secunde = (timp / 1000) % 60;
    unsigned long zecimi = (timp / 100) % 10;

    static unsigned long ultimaAfisare = 0;
    static bool ultimaStare = false;

    if (!modSchimbat &&
        ultimaAfisare == timp / 100 &&
        ultimaStare == cronometruPornit) {
        return;
    }

    ultimaAfisare = timp / 100;
    ultimaStare = cronometruPornit;

    if (modSchimbat) {
        display.setTextSize(2);
        display.setTextColor(GC9A01A_WHITE);
        display.setCursor(60, 65);
        display.print("Cronometru");
    }

    char buffer[20];

    snprintf(buffer, sizeof(buffer),
             "%02lu:%02lu:%02lu",
             ore, minute, secunde);

    display.setTextSize(3);
    display.setTextColor(GC9A01A_WHITE, GC9A01A_BLACK);
    display.setCursor(48, 105);
    display.print(buffer);

    display.setTextSize(2);
    display.setTextColor(GC9A01A_CYAN, GC9A01A_BLACK);
    display.setCursor(108, 140);
    display.print(".");
    display.print(zecimi);

    display.setTextSize(1);
    display.setTextColor(GC9A01A_WHITE, GC9A01A_BLACK);
    display.setCursor(99, 175);

    if (cronometruPornit)
        display.print("PORNIT");
    else
        display.print("OPRIT ");
}