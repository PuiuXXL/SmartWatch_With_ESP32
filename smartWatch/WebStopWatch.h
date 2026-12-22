const char WEB_STOPWATCH[] = R"HTML(
<!DOCTYPE html>
<html>
<head>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <title>Stopwatch</title>
</head>
<body>

    <h1>Stopwatch</h1>

    <p>
        <button onclick="sendCommand('start')">Start</button>
    </p>

    <p>
        <button onclick="sendCommand('stop')">Stop</button>
    </p>

    <p>
        <button onclick="sendCommand('reset')">Reset</button>
    </p>

    <p id="status"></p>

    <p><a href="/menu">Back to menu</a></p>

    <script>
        async function sendCommand(action) {

            try {
                const response = await fetch(
                    "/stopwatch/" + action,
                    {
                        method: "POST"
                    }
                );

                const message = await response.text();

                document.getElementById("status").innerText = message;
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