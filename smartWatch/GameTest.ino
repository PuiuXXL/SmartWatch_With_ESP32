void afisareGameTest(bool modSchimbat) {

    static int x = 112;
    static int y = 112;

    static unsigned long ultimaActualizare = 0;

    const int dimensiune = 16;
    const int viteza = 3;

    unsigned long timpActual = millis();

    if (modSchimbat) {

        x = 112;
        y = 112;

        ultimaActualizare = timpActual;

        display.fillRect(
            x, y,
            dimensiune, dimensiune,
            GC9A01A_CYAN
        );

        return;
    }

    if (timpActual - ultimaActualizare < 30)
        return;

    ultimaActualizare = timpActual;

    uint8_t input = getGameInput();

    int xNou = x;
    int yNou = y;

    if (input & GAME_UP)
        yNou -= viteza;

    if (input & GAME_DOWN)
        yNou += viteza;

    if (input & GAME_LEFT)
        xNou -= viteza;

    if (input & GAME_RIGHT)
        xNou += viteza;


    xNou = constrain(xNou, 40, 184);
    yNou = constrain(yNou, 40, 184);


    if (xNou == x && yNou == y)
        return;


    display.fillRect(
        x, y,
        dimensiune, dimensiune,
        GC9A01A_BLACK
    );

    x = xNou;
    y = yNou;

    display.fillRect(
        x, y,
        dimensiune, dimensiune,
        GC9A01A_CYAN
    );
}