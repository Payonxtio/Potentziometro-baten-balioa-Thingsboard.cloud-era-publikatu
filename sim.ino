#include <ESP8266WiFi.h>
#include <PubSubClient.h>

// WiFi
const char* ssid = "OLP";
const char* password = "oteitzaLP";

// ThingsBoard Cloud
const char* mqtt_server = "thingsboard.cloud";
const int mqtt_port = 1883;
const char* access_token = "pxuGkdt4BxctPGBjxRRh"; 

WiFiClient espClient;
PubSubClient client(espClient);

// Pinak
int sensorPin = 0;
int balioa = 0;

// WiFi conexioa
void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("WiFi-ra konektatzen: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi-ra konektatua!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

// MQTT rekonexioa
void reconnect() {
  while (!client.connected()) {
    Serial.print("ThingsBoard konektatzen...");
    // GARRATZITSUA: ThingsBoard-en usuarioa da Access Token-a
    if (client.connect("ESP8266_Client", access_token, NULL)) {
      Serial.println(" konektatua!");
    } else {
      Serial.print("Errorea rc=");
      Serial.print(client.state());
      Serial.println(" berriro 5 segundotan...");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(9600);
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
}

void loop() {
  // Aseguratu konektatuta gaudela datuak bidali aurretik
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  // Sentsorea irakurri eta mapeatu
  balioa = analogRead(sensorPin);
  balioa = map(balioa, 0, 1023, 0, 100);
  balioa = constrain(balioa, 0, 100);
  
  Serial.print("Sentsorearen balioa: ");
  Serial.println(balioa);

  // --- THINGSBOARD BIDALI ---
  // JSON formatuko mensajea sortu: {"Balioa": 42}
  String payload = "{\"balioa\":";
  payload += String(balioa);
  payload += "}";

  // Publikatu 
  if (client.publish("v1/devices/me/telemetry", payload.c_str())) {
    Serial.println("Datuak bidalita!");
  } else {
    Serial.println("Errorea bidaltzerakoan.");
  }

  // Itxaron 5 segundu
  delay(500); 
}
