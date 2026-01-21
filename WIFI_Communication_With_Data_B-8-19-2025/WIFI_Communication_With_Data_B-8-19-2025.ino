//Outside Arduino

#include <WiFiS3.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

// WiFi credentials
const char* ssid     = "";
const char* password = "";

// Static IP for Client
IPAddress local_IP(0, 0, 0, 0);
IPAddress gateway(0, 0, 0, 0);
IPAddress subnet(255, 255, 255, 0);

// Server IP (inside Arduino)
IPAddress server_IP(10, 224, 2, 120);

WiFiClient client;

// === OLED ===
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1, 1);

void setup() {
  Serial.begin(115200);

  WiFi.config(local_IP, gateway, subnet);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected.");
  Serial.print("Client IP: ");
  Serial.println(WiFi.localIP());

  // Connect to server
  Serial.print("Connecting to server...");
  while (!client.connect(server_IP, 5000)) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to server!");

  // Init OLED
  if (!display.begin(0x3C, true)) {
    Serial.println("OLED init failed!");
    while (1);
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(0, 0);
  display.println("Connected to Server");
  display.display();
  delay(2000);
  display.clearDisplay();
  display.display();
}

void loop() {
  if (client.connected() && client.available()) {
    String msg = client.readString();

    // Display received line
    display.clearDisplay();
    display.display();
    display.setCursor(0, 0);
    display.println(msg); // one line at a time
    display.display();

    Serial.println("From server: " + msg);
  }
}

