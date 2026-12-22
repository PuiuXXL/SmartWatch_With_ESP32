const char WEB_MENU[] = R"HTML(
<!DOCTYPE html>
<html>
<head>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <title>Main Menu</title>
</head>
<body>

    <h1>SmartWatch Menu</h1>

    <p>
        <button onclick="selectMode('clock')">
            Digital Clock
        </button>
    </p>

    <p>
        <button onclick="selectMode('stopwatch')">
            Stopwatch
        </button>
    </p>

    <p><button disabled>Timer</button></p>

    <p><button disabled>Dashboard</button></p>

    <p><button disabled>Video Player</button></p>

    <p><button disabled>Game</button></p>

    <p id="status"></p>

    <script>
        async function selectMode(mode) {

            try {
                const response = await fetch(
                    "/" + mode + "/select",
                    {
                        method: "POST"
                    }
                );

                const message = await response.text();

                document.getElementById("status").innerText = message;

                if (response.ok && mode === "stopwatch") {
                    window.location.href = "/stopwatch";
                }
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