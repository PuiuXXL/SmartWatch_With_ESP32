const char WEB_GAME[] = R"HTML(
<!DOCTYPE html>
<html>
<head>

    <meta name="viewport"
          content="width=device-width, initial-scale=1">

    <title>Game Controller</title>

    <style>

        body {
            text-align: center;
            font-family: Arial, sans-serif;
        }

        .controller {
            display: grid;
            grid-template-columns: repeat(3, 80px);
            gap: 8px;
            justify-content: center;
            margin: 30px 0;
        }

        .direction {
            width: 80px;
            height: 80px;
            font-size: 24px;
            touch-action: none;
            user-select: none;
            -webkit-user-select: none;
        }

    </style>

</head>

<body>

    <h1>Game Controller</h1>

    <p id="status">Connecting...</p>

    <div class="controller">

        <div></div>

        <button class="direction"
                data-bit="1"
                disabled>UP</button>

        <div></div>

        <button class="direction"
                data-bit="4"
                disabled>LEFT</button>

        <button class="direction"
                data-bit="2"
                disabled>DOWN</button>

        <button class="direction"
                data-bit="8"
                disabled>RIGHT</button>

    </div>

    <button onclick="exitGame()">Back to menu</button>


    <script>

        const socket = new WebSocket(
            "ws://" + window.location.hostname + ":81/"
        );

        const activePointers = new Map();

        const buttons = document.querySelectorAll(
            ".direction"
        );

        let ready = false;


        function sendInput() {

            if (!ready ||
                socket.readyState !== WebSocket.OPEN) {

                return;
            }

            let mask = 0;

            for (const bit of activePointers.values()) {

                mask |= bit;
            }

            socket.send(String(mask));
        }


        function clearInput() {

            activePointers.clear();

            sendInput();
        }


        socket.onopen = function() {

            document.getElementById("status").innerText =
                "WebSocket connected";
        };


        socket.onmessage = function(event) {

            if (event.data === "READY") {

                ready = true;

                buttons.forEach(button => {

                    button.disabled = false;
                });

                sendInput();
            }
        };


        socket.onclose = function() {

            ready = false;

            activePointers.clear();

            buttons.forEach(button => {

                button.disabled = true;
            });

            document.getElementById("status").innerText =
                "WebSocket disconnected";
        };


        socket.onerror = function() {

            document.getElementById("status").innerText =
                "WebSocket error";
        };


        buttons.forEach(button => {

            const bit = Number(button.dataset.bit);


            button.addEventListener("pointerdown", event => {

                event.preventDefault();

                if (!ready)
                    return;

                button.setPointerCapture(event.pointerId);

                activePointers.set(event.pointerId, bit);

                sendInput();
            });


            function releaseButton(event) {

                activePointers.delete(event.pointerId);

                sendInput();
            }


            button.addEventListener(
                "pointerup", releaseButton
            );

            button.addEventListener(
                "pointercancel", releaseButton
            );

            button.addEventListener(
                "lostpointercapture", releaseButton
            );

        });


        setInterval(sendInput, 150);


        window.addEventListener("blur", clearInput);


        document.addEventListener("visibilitychange", () => {

            if (document.hidden)
                clearInput();
        });


        async function exitGame() {

            clearInput();

            try {

                const response = await fetch(
                    "/game/exit",
                    {
                        method: "POST"
                    }
                );

                const message = await response.text();

                if (response.ok) {

                    socket.close();

                    window.location.href = "/menu";
                }
                else {

                    document.getElementById("status").innerText =
                        message;
                }
            }
            catch (error) {

                document.getElementById("status").innerText =
                    "Connection error";
            }
        }


        window.addEventListener("pagehide", function() {

            clearInput();

            socket.close();
        });

    </script>

</body>
</html>
)HTML";