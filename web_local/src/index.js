const mqtt = require('mqtt');
const { WebSocketServer } = require('ws');
const express = require('express');

const MQTT_BROKER = 'mqtt://broker.emqx.io:1883';
const MQTT_TOPIC  = 'pabloygabri/data';
const WS_PORT     = 3000;
const HTTP_PORT   = 8080;

const app     = express();
const wss     = new WebSocketServer({ port: WS_PORT });
const clients = new Set();

const mqttClient = mqtt.connect(MQTT_BROKER);

mqttClient.on('connect', () => {
    console.log(`MQTT conectado: ${MQTT_BROKER}`);
    mqttClient.subscribe(MQTT_TOPIC);
});

mqttClient.on('message', (topic, message) => {
    try {
        const { nivel, boton, valvula } = JSON.parse(message.toString());
        const data = JSON.stringify({ nivel, boton, valvula });
        for (const ws of clients) {
            if (ws.readyState === ws.OPEN) ws.send(data);
        }
        console.log(data);
    } catch (e) {
        console.error('Mensaje inválido:', e.message);
    }
});

wss.on('connection', (ws) => {
    clients.add(ws);
    ws.on('close', () => clients.delete(ws));
});

app.get('/', (req, res) => res.sendFile(__dirname + '/index.html'));
app.listen(HTTP_PORT, () => console.log(`http://localhost:${HTTP_PORT}`));
