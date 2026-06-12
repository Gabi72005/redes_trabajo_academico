const mqtt = require('mqtt');

const MQTT_BROKER = 'mqtt://broker.emqx.io:1883';
const MQTT_TOPIC  = 'pabloygabri/data';
const INTERVAL_MS = 1500;

const client = mqtt.connect(MQTT_BROKER);

const FASES = { ESPERANDO: 0, LLENANDO: 1, LLENO: 2 };
let fase   = FASES.ESPERANDO;
let nivel  = 5;
let espera = 0;

client.on('connect', () => {
    console.log(`Conectado. Publicando en "${MQTT_TOPIC}" cada ${INTERVAL_MS}ms`);

    setInterval(() => {
        let boton = 0, valvula = 0;

        if (fase === FASES.ESPERANDO) {
            nivel = Math.max(0, nivel - Math.floor(Math.random() * 6) - 3);
            if (nivel <= 5) { fase = FASES.LLENANDO; boton = 1; valvula = 1; }

        } else if (fase === FASES.LLENANDO) {
            nivel = Math.min(100, nivel + Math.floor(Math.random() * 5) + 3);
            boton = 1; valvula = 1;
            if (nivel >= 95) { fase = FASES.LLENO; valvula = 0; espera = 0; }

        } else if (fase === FASES.LLENO) {
            boton = 1;
            if (++espera >= 4) { fase = FASES.ESPERANDO; boton = 0; }
        }

        const payload = JSON.stringify({ nivel, boton, valvula });
        client.publish(MQTT_TOPIC, payload);
        console.log(payload);
    }, INTERVAL_MS);
});

client.on('error', (err) => console.error('MQTT error:', err));
