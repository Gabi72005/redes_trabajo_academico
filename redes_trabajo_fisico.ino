#include <Stepper.h>

#define PIN_BOTON          4
#define RXD1              16
#define TXD1              17
#define PIN_TRIG           9
#define PIN_ECHO          10
#define PASOS_POR_VUELTA 2048
#define VELOCIDAD_RPM     10
#define UNA_VUELTA       2048

#define ALTURA_BOTELLA_CM  30
#define DISTANCIA_LLENA_CM 12
#define UMBRAL_LLENA       90
#define UMBRAL_REARME      50
#define MEDIDAS_REARME      4

Stepper motor(PASOS_POR_VUELTA, 2, 42, 41, 40);

typedef enum { ESPERANDO_BOTELLA, LLENANDO } Estado;
Estado estado = ESPERANDO_BOTELLA;

bool botellaLlena = false;
int  medidasBajas = 0;

void setup() {
  Serial.begin(9600);
  Serial1.begin(9600, SERIAL_8N1, RXD1, TXD1);
  motor.setSpeed(VELOCIDAD_RPM);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_BOTON, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);
}

long medirDistanciaCm() {
  digitalWrite(PIN_TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);
  return pulseIn(PIN_ECHO, HIGH, 30000) * 0.0343 / 2;
}

int calcularPorcentaje(long d) {
  return constrain(map(d, ALTURA_BOTELLA_CM, DISTANCIA_LLENA_CM, 0, 100), 0, 100);
}

bool hayBotella() { return digitalRead(PIN_BOTON) == LOW; }

void abrirValvula()  { motor.step( UNA_VUELTA); }
void cerrarValvula() { motor.step(-UNA_VUELTA); }

void enviarDatos(int pct, bool botella) {
  String msg = String(pct) + "," + String(botella ? 1 : 0) + "," + String(estado == LLENANDO ? 1 : 0);
  Serial1.println(msg);
  Serial.println(msg);
}

void loop() {
  long distancia = medirDistanciaCm();
  if (distancia <= 0 || distancia > 400) { delay(500); return; }

  int  pct     = calcularPorcentaje(distancia);
  bool botella = hayBotella();
  enviarDatos(pct, botella);

  if (estado == ESPERANDO_BOTELLA) {
    if (botellaLlena) {
      medidasBajas = (pct < UMBRAL_REARME) ? medidasBajas + 1 : 0;
      if (medidasBajas >= MEDIDAS_REARME) { botellaLlena = false; medidasBajas = 0; }
      delay(500); return;
    }
    if (botella) { abrirValvula(); estado = LLENANDO; }
    delay(500); return;
  }

  if (!botella) {
    cerrarValvula();
    estado = ESPERANDO_BOTELLA;
  } else if (pct >= UMBRAL_LLENA) {
    cerrarValvula();
    botellaLlena = true;
    medidasBajas = 0;
    estado = ESPERANDO_BOTELLA;
  }
  delay(500);
}
