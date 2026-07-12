#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>

// ===== WIFI =====
const char* ssid = "AlimentadorESP32";
const char* password = "12345678";

// ===== SERVER =====
WebServer server(80);

// ===== SERVO =====
Servo servo;
int servoPin = 32;

// ===== ESTADO =====
bool feeding = false;
unsigned long feedTime = 0;

// ===== HTML TIPO APP =====
String pagina = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<style>
body {
  font-family: Arial;
  text-align: center;
  background: #f2f2f2;
}

button {
  font-size: 28px;
  padding: 20px;
  margin-top: 50px;
  border: none;
  border-radius: 15px;
  background: #4CAF50;
  color: white;
  width: 80%;
}

button:active {
  background: #3e8e41;
}
</style>
</head>

<body>
<h1>🐶 Alimentador</h1>

<button onclick="feed()">DAR COMIDA</button>

<p id="estado">Listo</p>

<script>
function feed() {
  document.getElementById("estado").innerHTML = "Enviando...";
  
  fetch("/feed")
    .then(response => response.text())
    .then(data => {
      document.getElementById("estado").innerHTML = "Comida servida ✔";
    })
    .catch(err => {
      document.getElementById("estado").innerHTML = "Error ❌";
    });
}
</script>

</body>
</html>
)rawliteral";

// ===== HANDLERS =====
void handleRoot() {
  server.send(200, "text/html", pagina);
}

void handleFeed() {
  if (!feeding) {
    feeding = true;
    servo.write(90);
    feedTime = millis();
  }
  server.send(200, "text/plain", "OK");
}

// ===== SETUP =====
void setup() {
  Serial.begin(115200);

  // SERVO (posición segura al inicio)
  servo.attach(servoPin);
  servo.write(0);

  // WIFI
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  Serial.println(WiFi.softAPIP());

  // SERVER
  server.on("/", handleRoot);
  server.on("/feed", handleFeed);
  server.begin();
}

// ===== LOOP =====
void loop() {
  server.handleClient();

  // cierre automático SIN BLOQUEO
  if (feeding && millis() - feedTime > 800) {
    servo.write(0);
    feeding = false;
  }
}
