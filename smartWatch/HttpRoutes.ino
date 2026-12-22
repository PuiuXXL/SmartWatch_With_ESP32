void proceseazaCerere(const String &requestLine) {

    if (requestLine.startsWith("POST /connect?")) {

        int ore, minute, secunde;

        int rezultat = sscanf(
            requestLine.c_str(),
            "POST /connect?h=%d&m=%d&s=%d",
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

    else if (!ceasSincronizat) {

        if (requestLine.startsWith("POST ")) {
            trimiteRaspuns("409 Conflict",
                           "text/plain", "Connect first");
        }
        else {
            trimiteRaspuns("200 OK", "text/html", WEB_PAGE);
        }
    }

    else if (requestLine.startsWith("GET /menu ")) {

        trimiteRaspuns("200 OK", "text/html", WEB_MENU);
    }

    else if (requestLine.startsWith("POST /clock/select ")) {

        modAfisare = CEAS_DIGITAL;

        trimiteRaspuns("200 OK", "text/plain", "Clock selected");
    }

    else if (requestLine.startsWith("GET /stopwatch ")) {

        trimiteRaspuns("200 OK", "text/html", WEB_STOPWATCH);
    }

    else if (requestLine.startsWith("POST /stopwatch/select ")) {

        modAfisare = CRONOMETRU;

        trimiteRaspuns("200 OK", "text/plain", "Stopwatch selected");
    }

    else if (requestLine.startsWith("POST /stopwatch/start ")) {

        modAfisare = CRONOMETRU;

        startStopwatch();

        trimiteRaspuns("200 OK", "text/plain", "Started");
    }

    else if (requestLine.startsWith("POST /stopwatch/stop ")) {

        modAfisare = CRONOMETRU;

        stopStopwatch();

        trimiteRaspuns("200 OK", "text/plain", "Stopped");
    }

    else if (requestLine.startsWith("POST /stopwatch/reset ")) {

        modAfisare = CRONOMETRU;

        resetStopwatch();

        trimiteRaspuns("200 OK", "text/plain", "Reset");
    }

    else {

        trimiteRaspuns("404 Not Found",
                       "text/plain", "Not found");
    }
}