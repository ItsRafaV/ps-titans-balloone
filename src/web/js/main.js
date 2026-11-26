import nipplejs from "nipplejs";

/* ========== Joystick ========== */

let x = 0, y = 0, timer;
let controlSocket;
let controlReconnectTimer;

const CONTROL_SOCKET_URL = `ws://${window.location.hostname}:82/`;
const CONTROL_RECONNECT_DELAY_MS = 1000;

const enviar = (x, y) => {
    if (controlSocket?.readyState === WebSocket.OPEN) {
        controlSocket.send(`${x},${y}`);
    }
};

const conectarControle = () => {
    clearTimeout(controlReconnectTimer);
    controlSocket = new WebSocket(CONTROL_SOCKET_URL);

    controlSocket.addEventListener("open", () => enviar(x, y));
    controlSocket.addEventListener("close", () => {
        controlReconnectTimer = setTimeout(conectarControle, CONTROL_RECONNECT_DELAY_MS);
    });
    controlSocket.addEventListener("error", () => controlSocket.close());
};

const joystick = nipplejs.create({
    zone: document.getElementById("pad"),
    mode: "static",
    position: { left: "50%", top: "50%" },
    size: pad.clientWidth * 0.8,
    restOpacity: 1,
    color: { front: "#ea580c", back: "rgba(234, 88, 12, .2)" },
});

joystick.on("start", () => {
    timer = setInterval(() => enviar(x.toFixed(2), y.toFixed(2)), 40);
});

joystick.on("move", ({ data }) => {
    x = data.vector.x;
    y = data.vector.y;
});

joystick.on("end", () => {
    clearInterval(timer);
    x = y = 0;
    enviar(0, 0);
});

conectarControle();

/* ====== Stream da câmera ====== */

const STREAM_URL = `http://${window.location.hostname}:81/stream`;
const RECONNECT_DELAY_MS = 1000;

const camera = document.getElementById("cam");
const loader = document.getElementById("loader");
const restartButton = document.getElementById("btn-reiniciar");

let reconnectTimer = null;

const refreshStream = () => {
    clearTimeout(reconnectTimer);
    camera.hidden = true;
    loader.hidden = false;
    camera.src = `${STREAM_URL}?t=${Date.now()}`;
};

camera.addEventListener("load", () => {
    camera.hidden = false;
    loader.hidden = true;
});

camera.addEventListener("error", () => {
    camera.hidden = true;
    loader.hidden = false;
    reconnectTimer = setTimeout(refreshStream, RECONNECT_DELAY_MS);
});

restartButton.addEventListener("click", () => {
    clearTimeout(reconnectTimer);
    refreshStream();
});

if (document.readyState === "complete") {
    refreshStream();
} else {
    window.addEventListener("load", refreshStream);
}
