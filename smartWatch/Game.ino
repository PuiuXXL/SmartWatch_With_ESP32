DoomDisplayAdapter doomDisplay(display);
DoomInputAdapter doomInput;

bool gamePornit = false;
bool gameFsMounted = false;


void afisareEroareGame(const char* mesaj) {

    display.fillScreen(GC9A01A_BLACK);

    display.setTextSize(2);
    display.setTextColor(GC9A01A_RED);

    display.setCursor(30, 100);
    display.print(mesaj);
}


void startGame() {

    if (gamePornit)
        return;

    clearGameInput();


    if (!LittleFS.begin(false)) {

        afisareEroareGame("Mount failed");

        return;
    }

    gameFsMounted = true;


    if (!LittleFS.exists("/doom1.wad")) {

        afisareEroareGame("WAD missing");

        LittleFS.end();
        gameFsMounted = false;

        return;
    }


    if (ESP.getFreePsram() < 6815744UL) {

        afisareEroareGame("Low PSRAM");

        LittleFS.end();
        gameFsMounted = false;

        return;
    }


    DG_FS = &LittleFS;

    DG_Display = &doomDisplay;

    doomInput.begin();
    DG_Input = &doomInput;


    display.fillScreen(GC9A01A_BLACK);

    display.setTextSize(2);
    display.setTextColor(GC9A01A_WHITE);

    display.setCursor(60, 100);
    display.print("Loading...");


    DoomGlue_Begin("/doom1.wad");

    configureDoomMenu();

    gamePornit = true;
}


void stopGame() {

    clearGameInput();

    if (gamePornit) {

        DoomGlue_Shutdown();

        gamePornit = false;
    }


    DG_Display = nullptr;
    DG_Input = nullptr;
    DG_FS = nullptr;


    if (gameFsMounted) {

        LittleFS.end();

        gameFsMounted = false;
    }
}


void handleGame(bool modSchimbat) {

    if (modSchimbat) {

        startGame();
    }

    if (gamePornit) {
        preventDoomDemo();
        DoomGlue_Tick();
    }
}