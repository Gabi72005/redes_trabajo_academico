# Servidor WebSocket que recibe datos MQTT y los muestra en una web

## Backend
Utilizamos Express para enerar un servidor HTTP con el cual servir la página web (index.html), aunque en verdad node haría las veces.
Nos conectamos a un broker MQTT con el paquete MQTT y nos suscribimos al topic "data". Por cada mensaje (on.message) recibido, lo enviamos a todos los clientes WebSocket conectados (for clients).

## Frontend
HTML a pelo sencillo con un script que inicializa la conexión websocket y actualiza el DOM con los datos, parseando el JSON y almacenando en un log.

## Cómo usar
!! Es necesario tener node !!

1. Instalar dependencias: `npm install`
2. Ejecutar el servidor: `node src/index.js`
3. Abrir el navegador en `http://localhost:3000` para ver los datos en tiempo real.

### Si no tienes una ESP para enviar datos

Ejecutar `npm run simulate` en una terminal aparte.