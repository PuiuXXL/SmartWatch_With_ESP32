bool temporizatorPornit = false;
bool temporizatorFinalizat = false;

unsigned long durataTimer = 0;
unsigned long timpTimerRamas = 0;
unsigned long ultimaActualizareTimer = 0;


void seteazaTemporizator(int minute, int secunde) {

    durataTimer = (minute * 60UL + secunde) * 1000UL;

    timpTimerRamas = durataTimer;

    temporizatorPornit = false;
    temporizatorFinalizat = false;
}


void actualizareTemporizator() {

    if (!temporizatorPornit)
        return;

    unsigned long timpActual = millis();

    unsigned long diferenta =
        timpActual - ultimaActualizareTimer;

    ultimaActualizareTimer = timpActual;

    if (diferenta >= timpTimerRamas) {

        timpTimerRamas = 0;

        temporizatorPornit = false;
        temporizatorFinalizat = true;
    }
    else {

        timpTimerRamas -= diferenta;
    }
}


bool pornesteTemporizator() {

    if (timpTimerRamas == 0)
        return false;

    if (!temporizatorPornit) {

        ultimaActualizareTimer = millis();

        temporizatorPornit = true;
        temporizatorFinalizat = false;
    }

    return true;
}


void opresteTemporizator() {

    actualizareTemporizator();

    temporizatorPornit = false;
}


void reseteazaTemporizator() {

    timpTimerRamas = durataTimer;

    temporizatorPornit = false;
    temporizatorFinalizat = false;
}


void afisareTemporizator(bool modSchimbat) {

    unsigned long secundeTotale =
        (timpTimerRamas + 999UL) / 1000UL;

    unsigned long minute = secundeTotale / 60;
    unsigned long secunde = secundeTotale % 60;

    static unsigned long ultimeleSecunde = 0;
    static int ultimaStare = -1;

    int stare = 0;

    if (temporizatorFinalizat)
        stare = 2;
    else if (temporizatorPornit)
        stare = 1;

    if (!modSchimbat &&
        ultimeleSecunde == secundeTotale &&
        ultimaStare == stare) {

        return;
    }

    ultimeleSecunde = secundeTotale;
    ultimaStare = stare;

    if (modSchimbat) {

        display.setTextSize(2);
        display.setTextColor(GC9A01A_WHITE);
        display.setCursor(48, 65);
        display.print("Temporizator");
    }

    char buffer[10];

    snprintf(buffer, sizeof(buffer),
             "%02lu:%02lu", minute, secunde);

    display.setTextSize(4);
    display.setCursor(60, 105);

    if (temporizatorFinalizat) {

        display.setTextColor(GC9A01A_RED,
                             GC9A01A_BLACK);
    }
    else {

        display.setTextColor(GC9A01A_WHITE,
                             GC9A01A_BLACK);
    }

    display.print(buffer);

    display.fillRect(35, 155, 170, 25, GC9A01A_BLACK);

    display.setTextSize(2);

    if (temporizatorFinalizat) {

        display.setTextColor(GC9A01A_RED);
        display.setCursor(66, 160);
        display.print("FINALIZAT");
    }
    else if (temporizatorPornit) {

        display.setTextColor(GC9A01A_WHITE);
        display.setCursor(84, 160);
        display.print("PORNIT");
    }
    else {

        display.setTextColor(GC9A01A_WHITE);
        display.setCursor(90, 160);
        display.print("OPRIT");
    }
}