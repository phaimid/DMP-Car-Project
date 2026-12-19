#include <WiFi.h>
#include <WiFiAP.h>
#include <WiFiClient.h>

const char *SSID = "CarWIFI";
const char *PASS = "drivinginmycaaaar";

const int port = 80;

// Initialize the server on the ESP32 board
WiFiServer server(port);

WiFiClient client;

void setup() {
  Serial2.begin(9600);
  // ESP32 boards have a delay with UART for some reason from a reset after
  // uploading new code to the development board
#if 1  // board was newly programmed
  delay(1000);
#else
  while (!Serial) {
    ;  // wait for serial port to connect. Needed for native USB
  }
#endif

  if (!WiFi.softAP(SSID, PASS)) {
    // Lock system in infinite loop in order to prevent further execution
    while (1)
      ;
  }

  // Start the server
  server.begin();
}

void loop() {
  if (!client || !client.connected()) {
    // empty serial
    while (Serial2.available()) {
      Serial2.read();
    }

    client = server.available();
    if (client) {
      client.setNoDelay(true);
    }
    delay(10);
    return;
  }

  // mega to wifi
  uint8_t buf[64];
  int len = 0;
  while (Serial2.available() && len < (int)sizeof(buf)) {
    buf[len++] = Serial2.read();
  }
  if (len > 0) {
    client.write(buf, len);
  }

  // wifi to mega
  while (client.available()) {
    char c = client.read();
    Serial2.write(c);
  }

  delay(1);
}