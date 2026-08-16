/*
  04_wifi_dashboard_esp32.ino
  IEEE RAS Rajarata — Embedded Systems Workshop, Stage 05 (bonus)

  ESP32 hosts its OWN webpage over Wi-Fi (Access Point mode) showing
  the live water level reading — no laptop app, no internet needed.
  Connect your phone to the ESP32's Wi-Fi network and open the shown
  IP address in a browser.

  Wiring: same as 03_final_project_esp32.ino
*/

#include <WiFi.h>
#include <WebServer.h>

const int TRIG_PIN = 4;
const int ECHO_PIN = 5;

const char* AP_SSID = "RAS-Workshop";
const char* AP_PASSWORD = "embedded2026";

WebServer server(80);
float latestDistance = 0;

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return latestDistance; // keep last good value
  return (duration * 0.0343) / 2.0;
}

void handleRoot() {
  String html = R"HTML(
<!DOCTYPE html><html><head><meta name="viewport" content="width=device-width, initial-scale=1">
<title>Water Level — Live</title>
<style>
  body{font-family:sans-serif;background:#0A0E14;color:#EDEEF2;text-align:center;padding-top:60px;}
  h1{font-size:1.2rem;color:#96A0B5;font-weight:400;}
  .val{font-size:4rem;color:#63D9C9;margin:20px 0;}
  .unit{font-size:1rem;color:#545F73;}
</style></head><body>
  <h1>Live Distance Reading</h1>
  <div class="val" id="d">--</div>
  <div class="unit">centimeters</div>
  <script>
    async function poll(){
      const r = await fetch('/distance');
      const t = await r.text();
      document.getElementById('d').textContent = t;
    }
    setInterval(poll, 500);
    poll();
  </script>
</body></html>)HTML";
  server.send(200, "text/html", html);
}

void handleDistance() {
  server.send(200, "text/plain", String(latestDistance, 1));
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  WiFi.softAP(AP_SSID, AP_PASSWORD);
  Serial.print("Connect to Wi-Fi: ");
  Serial.println(AP_SSID);
  Serial.print("Then open: http://");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/distance", handleDistance);
  server.begin();
}

void loop() {
  latestDistance = readDistanceCm();
  server.handleClient();
  delay(50);
}
