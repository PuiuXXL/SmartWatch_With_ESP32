void proceseazaCerere(const String &requestLine) {

  if (requestLine.startsWith("POST /connect?")) {

    int ore, minute, secunde;

    int rezultat = sscanf(
      requestLine.c_str(),
      "POST /connect?h=%d&m=%d&s=%d",
      &ore, &minute, &secunde);

    if (rezultat == 3 && ore >= 0 && ore < 24 && minute >= 0 && minute < 60 && secunde >= 0 && secunde < 60) {

      seteazaOra(ore, minute, secunde);

      modAfisare = CEAS_DIGITAL;
      modAnterior = -1;

      trimiteRaspuns("200 OK", "text/plain", "OK");
    } else {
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
    } else {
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

  else if (requestLine.startsWith("GET /timer ")) {

    trimiteRaspuns("200 OK", "text/html", WEB_TIMER);
  }

  else if (requestLine.startsWith("POST /timer/select ")) {

    modAfisare = TEMPORIZATOR;

    trimiteRaspuns("200 OK",
                   "text/plain", "Timer selected");
  }

  else if (requestLine.startsWith("POST /timer/set?")) {

    int minute, secunde;

    int rezultat = sscanf(
      requestLine.c_str(),
      "POST /timer/set?m=%d&s=%d",
      &minute, &secunde);

    if (rezultat == 2 && minute >= 0 && minute <= 99 && secunde >= 0 && secunde <= 59 && (minute > 0 || secunde > 0)) {

      seteazaTemporizator(minute, secunde);

      modAfisare = TEMPORIZATOR;

      trimiteRaspuns("200 OK",
                     "text/plain", "Timer configured");
    } else {

      trimiteRaspuns("400 Bad Request",
                     "text/plain", "Invalid duration");
    }
  }

  else if (requestLine.startsWith("POST /timer/start ")) {

    if (pornesteTemporizator()) {

      modAfisare = TEMPORIZATOR;

      trimiteRaspuns("200 OK",
                     "text/plain", "Started");
    } else {

      trimiteRaspuns("409 Conflict",
                     "text/plain", "Set or reset timer first");
    }
  }

  else if (requestLine.startsWith("POST /timer/pause ")) {

    modAfisare = TEMPORIZATOR;

    opresteTemporizator();

    trimiteRaspuns("200 OK",
                   "text/plain", "Paused");
  }

  else if (requestLine.startsWith("POST /timer/reset ")) {

    modAfisare = TEMPORIZATOR;

    reseteazaTemporizator();

    trimiteRaspuns("200 OK",
                   "text/plain", "Reset");
  }

  else if (requestLine.startsWith("GET /dashboard ")) {

    trimiteRaspuns("200 OK", "text/html", WEB_DASHBOARD);
  }

  else if (requestLine.startsWith("POST /dashboard/select ")) {

    modAfisare = DASHBOARD;

    trimiteRaspuns("200 OK",
                   "text/plain", "Dashboard selected");
  }

  else if (requestLine.startsWith("GET /dashboard/data ")) {

    char buffer[384];

    creeazaJsonDashboard(buffer, sizeof(buffer));

    trimiteRaspuns("200 OK",
                   "application/json", buffer);
  }

  else if (requestLine.startsWith("GET /game ")) {

    trimiteRaspuns("200 OK", "text/html", WEB_GAME);
  }

  else if (requestLine.startsWith("POST /game/select ")) {

    modAfisare = GAME;

    trimiteRaspuns("200 OK", "text/plain", "Game selected");
  }

  else if (requestLine.startsWith("POST /game/exit ")) {

    modAfisare = CEAS_DIGITAL;

    trimiteRaspuns("200 OK", "text/plain", "Game closed");
  }

  else {

    trimiteRaspuns("404 Not Found",
                   "text/plain", "Not found");
  }
}