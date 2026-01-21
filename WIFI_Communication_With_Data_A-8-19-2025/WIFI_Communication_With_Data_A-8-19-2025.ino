//Inside Arduino

#include <WiFiS3.h>

// WiFi credentials
const char* ssid     = "";
const char* password = "";

// Static IP configuration
IPAddress local_IP(0, 0, 0, 0);
IPAddress gateway(0, 0, 0, 0);
IPAddress subnet(255, 255, 255, 0);

WiFiServer server(5000);

// === Sensors ===
const int PIR_PIN = 2;
const int SOUND_PIN = A0;
const int LIGHT_PIN = A1;

unsigned long lastMotionTime = 0;
const unsigned long idleTimeout = 300000; // 5 min

void setup() {
  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);

  WiFi.config(local_IP, gateway, subnet);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected.");
  Serial.print("Server IP: ");
  Serial.println(WiFi.localIP());

  server.begin();
}

String classifyLight(int lightVal) {
  if (lightVal < 154) return "dark (" + String(lightVal) + ")";
  else if (lightVal < 461) return "dim (" + String(lightVal) + ")";
  else return "bright (" + String(lightVal) + ")";
}

String classifySound(int soundVal) {
  if (soundVal < 341) return "quiet (" + String(soundVal) + ")";
  else if (soundVal < 682) return "medium (" + String(soundVal) + ")";
  else return "loud (" + String(soundVal) + ")";
}

String classifyStatus(bool motion, String light) {
  if (motion) {
    lastMotionTime = millis();

    if (light.startsWith("dark")) return "in bed";
    else return "at desk";
  } else {
    if (millis() - lastMotionTime > idleTimeout) {
      return "out of room";
    } else {
      return "idle";
    }
  }
}

void loop() {
  WiFiClient client = server.accept();

  if (client) {
    Serial.println("Client connected");

    while (client.connected()) {
      // === Read sensors ===
      int pirVal = digitalRead(PIR_PIN);
      int lightVal = analogRead(LIGHT_PIN);
      int soundVal = analogRead(SOUND_PIN);

      String lightStatus = classifyLight(lightVal);
      String soundStatus = classifySound(soundVal);
      String roomStatus = classifyStatus(pirVal, lightStatus);

      // === Construct message ===
      String message = "Status: " + roomStatus + "\n";
      message += "Light: " + lightStatus + "\n";
      message += "Sound: " + soundStatus + "\n";
      message += "PIR: " + String(pirVal) + "\n";

      // Send to client
      client.println(message);

      Serial.println("Sent:\n" + message);

      delay(3000); // update every 3s
    }

    client.stop();
    Serial.println("Client disconnected");
  }
  
}

