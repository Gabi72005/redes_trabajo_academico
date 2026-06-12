const { SerialPort } = require('serialport');
const { ReadlineParser } = require('@serialport/parser-readline');
const mqtt = require('mqtt');

const SERIAL_PORT = process.env.SERIAL_PORT || 'COM3';
const BAUD_RATE = 9600;
const MQTT_BROKER = 'mqtt://broker.emqx.io:1883';
const MQTT_TOPIC = 'pabloygabri/data';

const mqttClient = mqtt.connect(MQTT_BROKER);

mqttClient.on('connect', () => {
    console.log(`Conectado al broker MQTT: ${MQTT_BROKER}`);

    const port = new SerialPort({ path: SERIAL_PORT, baudRate: BAUD_RATE });
    const parser = port.pipe(new ReadlineParser({ delimiter: '\n' }));

    port.on('open', () =>
        console.log(`Puerto serie ${SERIAL_PORT} abierto a ${BAUD_RATE} baudios`)
    );

    port.on('error', (err) => {
        console.error('Error serie:', err.message);
        console.error(`Comprueba que el Arduino está en ${SERIAL_PORT}.`);
        console.error('Puedes cambiar el puerto con: SERIAL_PORT=COM5 node src/serial_bridge.js');
    });

    parser.on('data', (line) => {
        line = line.trim();
        // Formato esperado: "nivel,boton,valvula"
        const parts = line.split(',');
        if (parts.length < 3) return;
        const nivel   = parseInt(parts[0]);
        const boton   = parseInt(parts[1]);
        const valvula = parseInt(parts[2]);
        if (isNaN(nivel) || isNaN(boton) || isNaN(valvula)) return;

        const payload = JSON.stringify({ nivel, boton, valvula });

        mqttClient.publish(MQTT_TOPIC, payload);
        console.log('Publicado:', payload);
    });
});

mqttClient.on('error', (err) => console.error('Error MQTT:', err));
