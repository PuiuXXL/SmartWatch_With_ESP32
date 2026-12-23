const uint8_t GAME_UP     = 1;
const uint8_t GAME_DOWN   = 2;
const uint8_t GAME_LEFT   = 4;
const uint8_t GAME_RIGHT  = 8;
const uint8_t GAME_A      = 16; //fire
const uint8_t GAME_B      = 32; //interactiune
const uint8_t GAME_START  = 64; //enter
const uint8_t GAME_SELECT = 128;//escape

uint8_t gameInputMask = 0;

unsigned long ultimaComandaGame = 0;


void setGameInput(uint8_t mask) {

    gameInputMask = mask;

    ultimaComandaGame = millis();
}


void clearGameInput() {

    gameInputMask = 0;
}


uint8_t getGameInput() {

    if (millis() - ultimaComandaGame >= 600UL) {

        clearGameInput();
    }

    return gameInputMask;
}