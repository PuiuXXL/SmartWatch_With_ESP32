WebSocketsServer gameSocketServer(81);

int controllerClient = -1;


void webSocketEvent(uint8_t num,
                    WStype_t type,
                    uint8_t* payload,
                    size_t length) {

    switch (type) {

        case WStype_CONNECTED:

            if (!ceasSincronizat ||
                modAfisare != GAME ||
                controllerClient != -1) {

                gameSocketServer.disconnect(num);
                return;
            }

            controllerClient = num;

            clearGameInput();

            gameSocketServer.sendTXT(num, "READY");

            break;


        case WStype_DISCONNECTED:

            if (controllerClient == num) {

                clearGameInput();

                controllerClient = -1;
            }

            break;


        case WStype_TEXT: {

            if (modAfisare != GAME ||
                controllerClient != num) {

                return;
            }

            if (length == 0 || length > 3)
                return;

            int valoare = 0;

            for (size_t i = 0; i < length; i++) {

                if (payload[i] < '0' ||
                    payload[i] > '9') {

                    return;
                }

                valoare = valoare * 10 +
                          (payload[i] - '0');
            }

            if (valoare >= 0 && valoare <= 255) {

                setGameInput(valoare);
            }

            break;
        }


        default:
            break;
    }
}


void initWebSocket() {

    gameSocketServer.begin();

    gameSocketServer.onEvent(webSocketEvent);
}


void handleWebSocket() {

    static bool aFostInGame = false;

    if (aFostInGame && modAfisare != GAME) {

        clearGameInput();

        gameSocketServer.disconnect();

        controllerClient = -1;
    }

    aFostInGame = (modAfisare == GAME);

    gameSocketServer.loop();
}