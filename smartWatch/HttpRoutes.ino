void proceseazaCerere(const String &requestLine) {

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

    else if (!ceasSincronizat) {

        trimiteRaspuns("200 OK", "text/html", WEB_PAGE);
    }

    else if (requestLine.startsWith("GET /menu ")) {

        trimiteRaspuns("200 OK", "text/html", WEB_MENU);
    }

    else if (requestLine.startsWith("GET /clock ")) {

        modAfisare = CEAS_DIGITAL;

        trimiteRaspuns("200 OK", "text/html", WEB_MENU);
    }

    else if (requestLine.startsWith("GET /stopwatch ")) {

        modAfisare = CRONOMETRU;

        trimiteRaspuns("200 OK", "text/html", WEB_STOPWATCH);
    }

    else if (requestLine.startsWith("GET /stopwatch/start ")) {

        modAfisare = CRONOMETRU;

        startStopwatch();

        trimiteRaspuns("200 OK", "text/html", WEB_STOPWATCH);
    }

    else if (requestLine.startsWith("GET /stopwatch/stop ")) {

        modAfisare = CRONOMETRU;

        stopStopwatch();

        trimiteRaspuns("200 OK", "text/html", WEB_STOPWATCH);
    }

    else if (requestLine.startsWith("GET /stopwatch/reset ")) {

        modAfisare = CRONOMETRU;

        resetStopwatch();

        trimiteRaspuns("200 OK", "text/html", WEB_STOPWATCH);
    }

    else {

        trimiteRaspuns("404 Not Found",
                       "text/plain", "Not found");
    }
}