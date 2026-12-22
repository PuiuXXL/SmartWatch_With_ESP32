const char WEB_PAGE[] = R"HTML(
<!DOCTYPE html>
<html>
<head>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <title>SmartWatch</title>
</head>
<body>

    <h1>SmartWatch</h1>

    <button onclick="connectWatch()">Connect</button>

    <p id="status">Waiting for connection...</p>

    <script>
        async function connectWatch() {

            const now = new Date();

            const h = now.getHours();
            const m = now.getMinutes();
            const s = now.getSeconds();

            try {
                const response = await fetch(
                    "/connect?h=" + h + "&m=" + m + "&s=" + s,
                    {
                        method: "POST"
                    }
                );

                const message = await response.text();

                if (response.ok) {
                    window.location.href = "/menu";
                }
                else {
                    document.getElementById("status").innerText = message;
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