#include <WiFi.h>
#include <WebServer.h>
#include <HTTPClient.h>

// ----------------------------
// CONFIG WIFI
// ----------------------------
const char* ssid = "Totalplay-2.4G-56f8";
const char* password = "Ruz6byRwMe5Hjt3F";

String serverIP = "http://192.168.100.9:5000/accion";  // IP de tu PC (Flask)

// ----------------------------
// PINES BOTONES
// ----------------------------
#define BTN_SELECCIONAR 15
#define BTN_ARRIBA      23
#define BTN_IZQUIERDA   19
#define BTN_ABAJO       22
#define BTN_DERECHA     21

// ----------------------------
// PINES LEDS
// ----------------------------
#define LED_ROJO 17
#define LED_VERDE 16

// Servidor para recibir órdenes desde Python
WebServer server(80);


// ---------------------------------------------------
// RECIBIR SEÑAL "CORRECTO" DESDE LA PC
// ---------------------------------------------------
void handleLedOK() {
  digitalWrite(LED_VERDE, HIGH);
  digitalWrite(LED_ROJO, LOW);
  server.send(200, "text/plain", "LED VERDE ENCENDIDO");

  // apagar después de 1.5 segundos
  delay(1500);
  digitalWrite(LED_VERDE, LOW);
}

// ---------------------------------------------------
// RECIBIR SEÑAL "INCORRECTO" DESDE LA PC
// ---------------------------------------------------
void handleLedFail() {
  digitalWrite(LED_ROJO, HIGH);
  digitalWrite(LED_VERDE, LOW);
  server.send(200, "text/plain", "LED ROJO ENCENDIDO");

  delay(1500);
  digitalWrite(LED_ROJO, LOW);
}


// ---------------------------------------------------
// ENVIAR ACCIONES A LA PC
// ---------------------------------------------------
void enviarAccion(String accion) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;

    http.begin(serverIP);
    http.addHeader("Content-Type", "application/x-www-form-urlencoded");

    String body = "accion=" + accion;
    int httpCode = http.POST(body);

    Serial.printf("Enviado: %s -> Código HTTP: %d\n", accion.c_str(), httpCode);
    http.end();
  }
}


void setup() {
  Serial.begin(115200);

  // ----------------------------
  // CONFIGURA BOTONES
  // ----------------------------
  pinMode(BTN_SELECCIONAR, INPUT_PULLUP);
  pinMode(BTN_ARRIBA, INPUT_PULLUP);
  pinMode(BTN_IZQUIERDA, INPUT_PULLUP);
  pinMode(BTN_ABAJO, INPUT_PULLUP);
  pinMode(BTN_DERECHA, INPUT_PULLUP);

  // ----------------------------
  // CONFIGURA LEDS
  // ----------------------------
  pinMode(LED_ROJO, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);

  digitalWrite(LED_ROJO, LOW);
  digitalWrite(LED_VERDE, LOW);

  // ----------------------------
  // WIFI
  // ----------------------------
  WiFi.begin(ssid, password);
  Serial.print("Conectando a WiFi...");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi conectado!");
  Serial.println("IP ESP32: ");
  Serial.println(WiFi.localIP());

  // ----------------------------
  // ENDPOINTS DEL ESP32
  // ----------------------------
  server.on("/led_ok", handleLedOK);
  server.on("/led_fail", handleLedFail);

  server.begin();
  Serial.println("Servidor ESP32 listo.");
}


void loop() {
  server.handleClient();

  if (digitalRead(BTN_SELECCIONAR) == LOW) enviarAccion("seleccionar");
  if (digitalRead(BTN_ARRIBA) == LOW) enviarAccion("arriba");
  if (digitalRead(BTN_IZQUIERDA) == LOW) enviarAccion("izquierda");
  if (digitalRead(BTN_ABAJO) == LOW) enviarAccion("abajo");
  if (digitalRead(BTN_DERECHA) == LOW) enviarAccion("derecha");

  delay(150);
}