const char WEB_TIMER[] = R"HTML(
<!DOCTYPE html>
<html>
<head>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <title>Timer</title>
</head>
<body>

    <h1>Timer</h1>

    <p>
        <label>Minutes:</label>
        <input type="number" id="minutes"
               min="0" max="99" value="0">
    </p>

    <p>
        <label>Seconds:</label>
        <input type="number" id="seconds"
               min="0" max="59" value="30">
    </p>

    <p>
        <button onclick="setTimer()">Set Timer</button>
    </p>

    <p>
        <button onclick="sendCommand('start')">Start</button>
    </p>

    <p>
        <button onclick="sendCommand('pause')">Pause</button>
    </p>

    <p>
        <button onclick="sendCommand('reset')">Reset</button>
    </p>

    <p id="status"></p>

    <p><a href="/menu">Back to menu</a></p>

    <script>

        function setTimer() {

            const m = Number(
                document.getElementById("minutes").value
            );

            const s = Number(
                document.getElementById("seconds").value
            );

            if (!Number.isInteger(m) ||
                !Number.isInteger(s) ||
                m < 0 || m > 99 ||
                s < 0 || s > 59 ||
                (m === 0 && s === 0)) {

                document.getElementById("status").innerText =
                    "Invalid duration!";

                return;
            }

            sendCommand("set?m=" + m + "&s=" + s);
        }


        async function sendCommand(action) {

            try {

                const response = await fetch(
                    "/timer/" + action,
                    {
                        method: "POST"
                    }
                );

                const message = await response.text();

                document.getElementById("status").innerText =
                    message;
            }
            catch (error) {

                document.getElementById("status").innerText =
                    "Connection error!";
            }
        }

    </script>

</body>
</html>
)HTML";