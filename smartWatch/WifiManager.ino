WiFiServer server(80);
WiFiClient client;

String currentLine = "";
String requestLine = "";

bool primaLinie = true;
bool wifiReady = false;

unsigned long timpConectare = 0;

void initWiFi() {
    if (!WiFi.softAP(SSID, PASS)) {
        return;
    }

    server.begin();
    wifiReady = true;
}

void trimiteRaspuns(const char* status,
                    const char* contentType,
                    const char* body) {
    client.print("HTTP/1.1 ");
    client.println(status);

    client.print("Content-Type: ");
    client.println(contentType);

    client.print("Content-Length: ");
    client.println(strlen(body));

    client.println("Connection: close");
    client.println("Cache-Control: no-store");
    client.println();

    client.print(body);
}

void proceseazaCerere() {
    if (requestLine.startsWith("GET /connect?")) {

        int ore, minute, secunde;

        int rezultat = sscanf(
            requestLine.c_str(),
            "GET /connect?h=%d&m=%d&s=%d",
            &ore, &minute, &secunde
        );

        if (rezultat == 3 &&
            ore >= 0 && ore < 24 &&
            minute >= 0 && minute < 60 &&
            secunde >= 0 && secunde < 60) {

            seteazaOra(ore, minute, secunde);

            modAfisare = CEAS_DIGITAL;
            modAnterior = -1;

            trimiteRaspuns("200 OK", "text/plain", "OK");
        }
        else {
            trimiteRaspuns("400 Bad Request",
                           "text/plain", "Invalid time");
        }
    }
    else if (requestLine.startsWith("GET / ")) {
        trimiteRaspuns("200 OK", "text/html", WEB_PAGE);
    }
    else {
        trimiteRaspuns("404 Not Found",
                       "text/plain", "Not found");
    }
}

void handleClient() {
    if (!wifiReady)
        return;

    if (!client.connected()) {
        client.stop();
        client = server.accept();

        if (!client)
            return;

        currentLine = "";
        requestLine = "";
        primaLinie = true;
        timpConectare = millis();
    }

    if (millis() - timpConectare > 2000) {
        client.stop();
        return;
    }

    while (client.available()) {
        char c = client.read();

        if (c == '\n') {
            if (currentLine.length() == 0) {

                proceseazaCerere();
                client.stop();
                return;
            }

            if (primaLinie) {
                requestLine = currentLine;
                primaLinie = false;
            }

            currentLine = "";
        }
        else if (c != '\r') {
            currentLine += c;
        }
    }
}