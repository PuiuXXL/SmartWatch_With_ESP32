const char WEB_GAME[] = R"HTML(
<!DOCTYPE html>
<html>
<head>

    <meta charset="UTF-8">

    <meta name="viewport"
          content="width=device-width, initial-scale=1, viewport-fit=cover">

    <title>Game Controller</title>

    <style>

        body {
            margin: 0;
            padding: 12px;
            padding-left: max(12px, env(safe-area-inset-left));
            padding-right: max(12px, env(safe-area-inset-right));
            padding-bottom: max(12px, env(safe-area-inset-bottom));

            box-sizing: border-box;

            min-height: 100vh;
            min-height: 100dvh;

            font-family: Arial, sans-serif;
            background: #14161d;
            color: white;

            display: flex;
            flex-direction: column;

            --key-size: clamp(56px, 21vh, 86px);
            --joy-size: clamp(134px, 52vh, 220px);

            user-select: none;
            -webkit-user-select: none;
        }

        .topbar {
            display: flex;
            justify-content: space-between;
            align-items: center;
            gap: 12px;
        }

        #status {
            margin: 8px 0;
            font-size: 14px;
        }

        .controller {
            flex: 1;
            display: flex;
            justify-content: space-between;
            align-items: center;
            gap: 20px;
            padding: 8px 0;
        }


        /* JOYSTICK */

        .joystick {
            position: relative;

            width: var(--joy-size);
            height: var(--joy-size);

            background: #222630;

            border: 2px solid #424754;
            border-radius: 50%;

            box-sizing: border-box;

            touch-action: none;
            -webkit-touch-callout: none;
        }

        .joystick-ring {
            position: absolute;

            top: 20%;
            left: 20%;
            right: 20%;
            bottom: 20%;

            border: 2px dashed #424754;
            border-radius: 50%;

            pointer-events: none;
        }

        .knob {
            position: absolute;

            top: 50%;
            left: 50%;

            width: 42%;
            height: 42%;

            border-radius: 50%;
            background: #626b79;
            border: 2px solid #7d8798;

            box-sizing: border-box;

            transform: translate(-50%, -50%);

            pointer-events: none;
        }

        .joystick:active .knob {
            background: #8590a0;
        }

        .joystick.disabled {
            opacity: 0.4;
        }


        /* ACTION BUTTONS */

        .actions {
            display: grid;

            grid-template-columns: repeat(2, var(--key-size));

            gap: 12px;
        }

        .direction {
            width: var(--key-size);
            height: var(--key-size);

            padding: 0;

            font-size: 16px;
            font-weight: bold;

            background: #303440;
            color: white;

            border: none;
            border-radius: 12px;

            touch-action: none;
            user-select: none;
            -webkit-user-select: none;
            -webkit-touch-callout: none;
        }

        .direction:active {
            filter: brightness(1.5);
        }

        .direction:disabled {
            opacity: 0.4;
        }

        .fire {
            background: #b73838;
        }

        .use {
            background: #2563b9;
        }

        .esc {
            grid-column: 1 / -1;
            justify-self: end;

            height: 40px;
        }

        .exit {
            padding: 10px 16px;

            border: none;
            border-radius: 8px;

            background: #303440;
            color: white;

            white-space: nowrap;
        }

        @media (orientation: portrait) {

            .controller {
                flex-direction: column;
                justify-content: center;
                gap: 30px;
            }

        }

    </style>

</head>

<body>

    <div class="topbar">

        <p id="status">Connecting...</p>

        <button class="exit" onclick="exitGame()">
            Exit Game
        </button>

    </div>


    <div class="controller">

        <div id="joystick" class="joystick disabled">

            <div class="joystick-ring"></div>

            <div id="knob" class="knob"></div>

        </div>


        <div class="actions">

            <button class="direction esc"
                    data-bit="128"
                    disabled>ESC</button>

            <button class="direction fire"
                    data-bit="16"
                    disabled>FIRE</button>

            <button class="direction use"
                    data-bit="32"
                    disabled>USE</button>

        </div>

    </div>


    <script>

        const socket = new WebSocket(
            "ws://" + window.location.hostname + ":81/"
        );


        const activePointers = new Map();

        const buttons = document.querySelectorAll(
            ".direction"
        );

        const joystick = document.getElementById("joystick");
        const knob = document.getElementById("knob");


        let ready = false;
        let joystickPointer = null;


        // Trimiterea comenzilor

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

            joystickPointer = null;

            knob.style.transform =
                "translate(-50%, -50%)";

            sendInput();
        }


        // WebSocket

        socket.onopen = function() {

            document.getElementById("status").innerText =
                "WebSocket connected";
        };


        socket.onmessage = function(event) {

            if (event.data === "READY") {

                ready = true;

                joystick.classList.remove("disabled");

                buttons.forEach(button => {
                    button.disabled = false;
                });

                sendInput();
            }
        };


        socket.onclose = function() {

            ready = false;

            clearInput();

            joystick.classList.add("disabled");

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


        // JOYSTICK

        function updateJoystick(event) {

            const rect = joystick.getBoundingClientRect();

            const centerX = rect.left + rect.width / 2;
            const centerY = rect.top + rect.height / 2;

            const dx = event.clientX - centerX;
            const dy = event.clientY - centerY;

            const distance = Math.hypot(dx, dy);

            const radius = rect.width / 2;

            const deadZone = radius * 0.24;

            const maxDistance =
                (rect.width - knob.offsetWidth) / 2;


            // Limitarea deplasarii vizuale a joystickului

            let visualX = dx;
            let visualY = dy;

            if (distance > maxDistance) {

                visualX = dx / distance * maxDistance;
                visualY = dy / distance * maxDistance;
            }

            knob.style.transform =
                "translate(-50%, -50%) translate(" +
                visualX + "px, " + visualY + "px)";


            // Determinarea directiei

            let mask = 0;

            if (distance > deadZone) {

                const normalX = dx / distance;
                const normalY = dy / distance;

                const threshold = 0.45;

                if (normalY < -threshold)
                    mask |= 1;      // UP

                if (normalY > threshold)
                    mask |= 2;      // DOWN

                if (normalX < -threshold)
                    mask |= 4;      // LEFT

                if (normalX > threshold)
                    mask |= 8;      // RIGHT
            }


            // Trimitem imediat doar daca directia s-a schimbat

            const previousMask =
                activePointers.get(event.pointerId);

            if (previousMask !== mask) {

                activePointers.set(event.pointerId, mask);

                sendInput();
            }
        }


        joystick.addEventListener("pointerdown", event => {

            event.preventDefault();

            if (!ready || joystickPointer !== null)
                return;

            joystickPointer = event.pointerId;

            joystick.setPointerCapture(event.pointerId);

            updateJoystick(event);
        });


        joystick.addEventListener("pointermove", event => {

            if (event.pointerId === joystickPointer) {

                updateJoystick(event);
            }
        });


        function releaseJoystick(event) {

            if (event.pointerId !== joystickPointer)
                return;

            activePointers.delete(event.pointerId);

            joystickPointer = null;

            knob.style.transform =
                "translate(-50%, -50%)";

            sendInput();
        }


        joystick.addEventListener(
            "pointerup", releaseJoystick
        );

        joystick.addEventListener(
            "pointercancel", releaseJoystick
        );

        joystick.addEventListener(
            "lostpointercapture", releaseJoystick
        );


        // FIRE, USE, ESC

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


        // Heartbeat

        setInterval(sendInput, 150);


        window.addEventListener("blur", clearInput);


        document.addEventListener("visibilitychange", () => {

            if (document.hidden)
                clearInput();
        });


        // Iesirea din joc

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