#include <WiFi.h>

const char *SSID = "CarWIFI";
const char *PASS = "drivinginmycaaaar";

const char* host = "192.168.4.1";  // Default address of the server
const int port = 80;               // Default port. You can put any value, as long as
                                   // the client and server are the same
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

  // We start by connecting to a WiFi network
  WiFi.begin(SSID, PASS);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
}

unsigned long lastRecv = 0;

void loop() {
  if (!client.connected()) {
    if (!client.connect(host, port)) {
      delay(1000);
      return;
    }
    client.setNoDelay(true);
    lastRecv = millis();
  }

  // wifi to uno
  while (client.available()) {
    char c = client.read();
    Serial2.write(c);
    lastRecv = millis();
  }

  // uno to wifi
  while (Serial2.available()) {
    char c = Serial2.read();
    client.write(c);
  }

  // timeout
  if (millis() - lastRecv > 5000) {
    client.stop();
    return;
  }

  delay(1);
}