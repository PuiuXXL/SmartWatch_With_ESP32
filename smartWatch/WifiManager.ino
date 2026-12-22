const char *SSID = "SmartWatch";
const char *PASS = "12345678";

WiFiServer server(80);
WiFiClient client;

String currentLine = "";
unsigned long timpConectare = 0;
bool wifiReady = false;

void initWiFi() {
    // Cream reteaua Wi-Fi
    if (!WiFi.softAP(SSID, PASS)) {
        return;
    }

    // Pornim serverul
    server.begin();
    wifiReady = true;
}

void handleClient() {
    if (!wifiReady)
        return;

    // Verificam daca avem un client nou
    if (!client.connected()) {
        client.stop();
        client = server.accept();

        if (!client)
            return;

        currentLine = "";
        timpConectare = millis();
    }

    // Timeout de 2 secunde
    if (millis() - timpConectare > 2000) {
        client.stop();
        return;
    }

    // Citim cererea HTTP
    while (client.available()) {
        char c = client.read();

        if (c == '\n') {
            if (currentLine.length() == 0) {

                client.println("HTTP/1.1 200 OK");
                client.println("Content-Type: text/html");
                client.println("Connection: close");
                client.println();

                client.println("<h1>SmartWatch</h1>");
                client.println("<p>Server functional!</p>");

                client.stop();
                return;
            }

            currentLine = "";
        }
        else if (c != '\r') {
            currentLine += c;
        }
    }
}