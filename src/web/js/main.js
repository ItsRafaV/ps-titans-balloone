import nipplejs from "nipplejs";

/* ========== Joystick ========== */

const enviar = (x, y) => console.log("enviar", x, y);

const joystick = nipplejs.create({
    zone: document.getElementById("pad"),
    mode: "static",
    position: { left: "50%", top: "50%" },
    size: pad.clientWidth * 0.8,
    restOpacity: 1,
    color: { front: "#ea580c", back: "rgba(234, 88, 12, .2)" },
});

let x = 0, y = 0, timer;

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

/* ========== Stream da câmera ========== */

const STREAM_URL = `http://${location.hostname}:81/stream`;
const cam = document.getElementById("cam");
let reconectar;

const carregarStream = () => {
    clearTimeout(reconectar);
    cam.removeAttribute("src");
    reconectar = setTimeout(() => {
        cam.src = `${STREAM_URL}?t=${Date.now()}`;
    }, 200);
};

window.carregarStream = carregarStream;

carregarStream();
