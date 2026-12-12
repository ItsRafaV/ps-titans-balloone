import nipplejs from "nipplejs";

/* ========== Joystick ========== */

let x = 0, y = 0, timer;
let controlSocket;
let controlReconnectTimer;
let controlEvents; // AbortController dos listeners do socket atual

const CONTROL_SOCKET_URL = `ws://${window.location.hostname}:82/`;
const CONTROL_RECONNECT_DELAY_MS = 1000;

const enviar = (x, y) => {
    if (controlSocket?.readyState === WebSocket.OPEN) {
        controlSocket.send(`${x},${y}`);
    }
};

const conectarControle = () => {
    clearTimeout(controlReconnectTimer);

    // descarta a conexão anterior sem disparar a reconexão automática
    controlEvents?.abort();
    controlSocket?.close();

    controlEvents = new AbortController();
    const { signal } = controlEvents;
    const socket = new WebSocket(CONTROL_SOCKET_URL);
    controlSocket = socket;

    socket.addEventListener("open", () => enviar(x, y), { signal });
    socket.addEventListener("close", () => {
        controlReconnectTimer = setTimeout(conectarControle, CONTROL_RECONNECT_DELAY_MS);
    }, { signal });
    socket.addEventListener("error", () => socket.close(), { signal });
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
    clearInterval(timer);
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

/* ====== Stream da câmera ====== */

const STREAM_URL = `http://${window.location.hostname}:81/stream`;
const RECONNECT_DELAY_MS = 1000;

const camera = document.getElementById("cam");
const loader = document.getElementById("loader");
const restartButton = document.getElementById("btn-reiniciar");

let reconnectTimer = null;

const refreshCamera = () => {
    clearTimeout(reconnectTimer);
    camera.hidden = true;
    loader.hidden = false;
    camera.src = `${STREAM_URL}?t=${Date.now()}`;
};

const refreshStream = () => {
    conectarControle();
    refreshCamera();
};

camera.addEventListener("load", () => {
    camera.hidden = false;
    loader.hidden = true;
});

camera.addEventListener("error", () => {
    camera.hidden = true;
    loader.hidden = false;
    clearTimeout(reconnectTimer);
    reconnectTimer = setTimeout(refreshCamera, RECONNECT_DELAY_MS); // só a câmera
});

restartButton.addEventListener("click", refreshStream);

if (document.readyState === "complete") {
    refreshStream();
} else {
    window.addEventListener("load", refreshStream);
}
