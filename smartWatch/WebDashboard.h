const char WEB_DASHBOARD[] = R"HTML(
<!DOCTYPE html>
<html>
<head>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <title>Dashboard</title>
</head>
<body>

    <h1>System Dashboard</h1>

    <p>Heap available: <span id="heap"></span></p>

    <p>PSRAM available: <span id="psram"></span></p>

    <p>Flash: <span id="flash"></span></p>

    <p>CPU: <span id="cpu"></span></p>

    <p>Chip temperature: <span id="temperature"></span></p>

    <p>WiFi clients: <span id="clients"></span></p>

    <p>Uptime: <span id="uptime"></span></p>

    <p id="status"></p>

    <p><a href="/menu">Back to menu</a></p>

    <script>

        function formatUptime(seconds) {

            const h = Math.floor(seconds / 3600);
            const m = Math.floor(seconds / 60) % 60;
            const s = seconds % 60;

            return String(h).padStart(2, "0") + ":" +
                   String(m).padStart(2, "0") + ":" +
                   String(s).padStart(2, "0");
        }


        async function updateDashboard() {

            try {

                const response = await fetch(
                    "/dashboard/data"
                );

                if (!response.ok)
                    throw new Error("Request failed");

                const data = await response.json();

                document.getElementById("heap").innerText =
                    (data.heapFree / 1024).toFixed(1) + " / " +
                    (data.heapTotal / 1024).toFixed(1) + " KB";

                document.getElementById("psram").innerText =
                    data.psramTotal === 0
                    ? "Not available"
                    : (data.psramFree / 1048576).toFixed(2) + " / " +
                      (data.psramTotal / 1048576).toFixed(2) + " MB";

                document.getElementById("flash").innerText =
                    (data.flash / 1048576).toFixed(0) + " MB";

                document.getElementById("cpu").innerText =
                    data.cpu + " MHz";

                document.getElementById("temperature").innerText =
                    data.temperature === null
                    ? "Not available"
                    : data.temperature + " C";

                document.getElementById("clients").innerText =
                    data.clients;

                document.getElementById("uptime").innerText =
                    formatUptime(data.uptime);

                document.getElementById("status").innerText =
                    "";
            }
            catch (error) {

                document.getElementById("status").innerText =
                    "Connection error!";
            }
            finally {

                setTimeout(updateDashboard, 2000);
            }
        }

        updateDashboard();

    </script>

</body>
</html>
)HTML";