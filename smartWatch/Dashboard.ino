struct DashboardData {

    unsigned long heapTotal;
    unsigned long heapFree;

    unsigned long psramTotal;
    unsigned long psramFree;

    unsigned long flash;
    unsigned long cpu;
    unsigned long clients;
    unsigned long uptime;

    float temperatura;
};

DashboardData dateDashboard;


void citesteDashboard() {

    dateDashboard.heapTotal = ESP.getHeapSize();
    dateDashboard.heapFree = ESP.getFreeHeap();

    dateDashboard.psramTotal = ESP.getPsramSize();
    dateDashboard.psramFree = ESP.getFreePsram();

    dateDashboard.flash = ESP.getFlashChipSize();

    dateDashboard.cpu = ESP.getCpuFreqMHz();

    dateDashboard.clients = WiFi.softAPgetStationNum();

    dateDashboard.uptime = millis() / 1000UL;

    dateDashboard.temperatura = temperatureRead();
}


unsigned long procentUtilizat(unsigned long total,
                               unsigned long liber) {

    if (total == 0)
        return 0;

    return ((total - liber) * 100UL) / total;
}


void linieDashboard(int y, const char* text) {

    display.fillRect(0, y, 240, 16, GC9A01A_BLACK);

    display.setTextSize(2);
    display.setTextColor(GC9A01A_WHITE);

    int latime = strlen(text) * 12;

    display.setCursor((240 - latime) / 2, y);

    display.print(text);
}


void baraDashboard(int y, unsigned long procent) {

    display.fillRect(45, y, 150, 5, 0x4208);

    int latime = (150 * procent) / 100;

    display.fillRect(45, y, latime, 5,
                     GC9A01A_CYAN);
}


void afisareDashboard(bool modSchimbat) {

    static unsigned long ultimaAfisare = 0;

    unsigned long timpActual = millis();

    if (!modSchimbat &&
        timpActual - ultimaAfisare < 1000) {

        return;
    }

    ultimaAfisare = timpActual;

    citesteDashboard();

    if (modSchimbat) {

        display.setTextSize(2);
        display.setTextColor(GC9A01A_WHITE);
        display.setCursor(54, 32);
        display.print("SYSTEM INFO");
    }

    char buffer[32];

    // HEAP

    unsigned long heapProcent = procentUtilizat(
        dateDashboard.heapTotal,
        dateDashboard.heapFree
    );

    snprintf(buffer, sizeof(buffer),
             "Heap: %lu%%", heapProcent);

    linieDashboard(56, buffer);
    baraDashboard(74, heapProcent);


    // PSRAM

    unsigned long psramProcent = procentUtilizat(
        dateDashboard.psramTotal,
        dateDashboard.psramFree
    );

    if (dateDashboard.psramTotal == 0) {

        linieDashboard(86, "PSRAM: N/A");
    }
    else {

        snprintf(buffer, sizeof(buffer),
                 "PSRAM: %lu%%", psramProcent);

        linieDashboard(86, buffer);
    }

    baraDashboard(104, psramProcent);


    // FLASH

    snprintf(buffer, sizeof(buffer),
             "Flash: %lu MB",
             dateDashboard.flash / 1048576UL);

    linieDashboard(118, buffer);


    // CPU

    snprintf(buffer, sizeof(buffer),
             "CPU: %lu MHz", dateDashboard.cpu);

    linieDashboard(136, buffer);


    // TEMPERATURA

    if (isfinite(dateDashboard.temperatura)) {

        snprintf(buffer, sizeof(buffer),
                 "Temp: %.1f C",
                 dateDashboard.temperatura);
    }
    else {

        snprintf(buffer, sizeof(buffer), "Temp: N/A");
    }

    linieDashboard(154, buffer);


    // CLIENTI WIFI

    snprintf(buffer, sizeof(buffer),
             "Clients: %lu", dateDashboard.clients);

    linieDashboard(172, buffer);


    // UPTIME

    unsigned long ore = dateDashboard.uptime / 3600;
    unsigned long minute = (dateDashboard.uptime / 60) % 60;
    unsigned long secunde = dateDashboard.uptime % 60;

    snprintf(buffer, sizeof(buffer),
             "%02lu:%02lu:%02lu",
             ore, minute, secunde);

    linieDashboard(190, buffer);
}


void creeazaJsonDashboard(char* buffer, size_t dimensiune) {

    citesteDashboard();

    char temperatura[16];

    if (isfinite(dateDashboard.temperatura)) {

        snprintf(temperatura, sizeof(temperatura),
                 "%.1f", dateDashboard.temperatura);
    }
    else {

        snprintf(temperatura, sizeof(temperatura), "null");
    }

    snprintf(buffer, dimensiune,

        "{\"heapTotal\":%lu,"
        "\"heapFree\":%lu,"
        "\"psramTotal\":%lu,"
        "\"psramFree\":%lu,"
        "\"flash\":%lu,"
        "\"cpu\":%lu,"
        "\"clients\":%lu,"
        "\"uptime\":%lu,"
        "\"temperature\":%s}",

        dateDashboard.heapTotal,
        dateDashboard.heapFree,
        dateDashboard.psramTotal,
        dateDashboard.psramFree,
        dateDashboard.flash,
        dateDashboard.cpu,
        dateDashboard.clients,
        dateDashboard.uptime,
        temperatura
    );
}