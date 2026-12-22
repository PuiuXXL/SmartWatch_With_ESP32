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

                proceseazaCerere(requestLine);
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