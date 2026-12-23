#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>
#include <WiFi.h>
#include "WebPage.h"
#include "WebStopWatch.h"
#include "WebMenu.h"
#include "WebTimer.h"
#include <math.h>
#include "WebDashboard.h"
#include <WebSocketsServer.h>
#include "WebGame.h"
#include <FS.h>
#include <LittleFS.h>
#include <doomgeneric.h>
#include <doomgeneric_fs.h>
#include <DoomGlue.h>
#include "DoomDisplayAdapter.h"
#include "DoomInputAdapter.h"

#define TFT_CS  10
#define TFT_DC  9
#define TFT_RST 14
#define TFT_SCL 12
#define TFT_SDA 11

const char *SSID = "SmartWatch";
const char *PASS = "12345678";

Adafruit_GC9A01A display(TFT_CS, TFT_DC, TFT_RST);

enum {
    CONECTARE,
    CEAS_DIGITAL,
    CRONOMETRU,
    TEMPORIZATOR,
    DASHBOARD,
    VIDEO_PLAYER,
    GAME
};

int modAfisare = CONECTARE;
int modAnterior = -1;

void handleDisplay(bool secundaNoua){
    bool modSchimbat = modAfisare != modAnterior;

    if(modSchimbat){
        if(modAnterior == GAME){
            stopGame();
        }

        display.fillScreen(GC9A01A_BLACK);
        modAnterior = modAfisare;
    }

    switch(modAfisare){
        case CONECTARE:
            if(modSchimbat){
                afisareConectare();
            }
            break;

        case CEAS_DIGITAL:
            if(modSchimbat || secundaNoua){
                afisareCeas();
            }
            break;

        case CRONOMETRU:
            displayStopwatch(modSchimbat);
            break;
        
        case TEMPORIZATOR:
            afisareTemporizator(modSchimbat);
            break;

        case DASHBOARD:
            afisareDashboard(modSchimbat);
            break;

        case VIDEO_PLAYER:
            break;

        case GAME:
            handleGame(modSchimbat);
            break;
    }
}

void setup() {
    initDisplay();
    initClock();
    initWiFi();
    initWebSocket();
    //showMemoryInfo();
}

void loop() {
    bool secundaNoua = actualizareCeas();
    handleClient();
    handleWebSocket();
    actualizareTemporizator();
    handleDisplay(secundaNoua);


    // actualizareCeas();
    // handleClient();
}