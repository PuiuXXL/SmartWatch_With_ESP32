int h = 12;
int m = 0;
int s = 0;

unsigned long timpAnterior = 0;

void initClock() {
    timpAnterior = millis();

    display.fillScreen(GC9A01A_BLACK);
    afisareCeas();
}

void actualizareCeas() {
    unsigned long timpActual = millis();
    bool modificat = false;

    while (timpActual - timpAnterior >= 1000) {
        timpAnterior += 1000;
        s++;
        modificat = true;

        if (s == 60) {
            s = 0;
            m++;
        }

        if (m == 60) {
            m = 0;
            h++;
        }

        if (h == 24) {
            h = 0;
        }
    }

    if (modificat) {
        afisareCeas();
    }
}

void afisareCeas() {
    display.setTextSize(4);
    display.setTextColor(GC9A01A_WHITE, GC9A01A_BLACK);
    display.setCursor(24, 104);

    if (h < 10)
        display.print("0");
    display.print(h);
    display.print(":");

    if (m < 10)
        display.print("0");
    display.print(m);
    display.print(":");

    if (s < 10)
        display.print("0");
    display.print(s);
}