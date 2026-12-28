#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>

#include "matrix.h"
#include "animation.h"
#include "fire.h"

#define DATA_PIN 27


const char* WIFI_SSID = "...";
const char* WIFI_PASS = "...";

const uint32_t FRAME_MS = 16;          // about 60 FPS

Pulse pulse(CRGB(255, 0, 255));
Rain rain;
LivingFire fire(FIRE);

struct Entry {
  const char* name;
  Animation* animation;
};
Entry entries[] = {
  { "Fire", &fire },
  { "Pulse", &pulse },
  { "Rain", &rain },
};

const int COUNT = sizeof(entries) / sizeof(entries[0]);

WebServer server(80);

int current = 0;
uint32_t startTime = 0;
uint32_t lastFrame = 0;

void selectAnimation(int index)
{
  current = index;
  startTime = lastFrame = millis();
  FastLED.clear();
  entries[current].animation->start();
}

// GET /  → page with one button per animation
void handleRoot() {
  String html =
    "<!DOCTYPE html><html><head><meta charset='utf-8'>"
    "<meta name='viewport' content='width=device-width'>"
    "<title>LED matrix</title><style>"
    "body{font-family:sans-serif;max-width:400px;margin:auto;padding:16px}"
    "button{width:100%;padding:16px;margin:6px 0;font-size:18px}"
    ".on{background:#f80;color:#000}"
    "</style></head><body><h1>LED matrix</h1>"
    "<form method='post' action='/set'>";
  for (int i = 0; i < COUNT; i++) {
    html += "<button name='i' value='" + String(i) + "'";
    if (i == current) html += " class='on'";
    html += ">" + String(entries[i].name) + "</button>";
  }
  html += "</form></body></html>";
  server.send(200, "text/html", html);
}

// POST /set  → switch, then go back to the page
void handleSet() {
  int i = server.hasArg("i") ? server.arg("i").toInt() : -1;
  if (i < 0 || i >= COUNT) {
    server.send(400, "text/plain", "Invalid animation");
    return;
  }
  selectAnimation(i);
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup()
{
  Serial.begin(115200);

  FastLED.addLeds<WS2812B, DATA_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(20);
  FastLED.setMaxPowerInVoltsAndMilliamps(5, 1500);
  selectAnimation(0);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  uint32_t begin = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - begin < 10000) delay(200);

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("Open http://");
    Serial.println(WiFi.localIP());
    MDNS.begin("matrix");            // http://matrix.local
  } else {
    Serial.println("Wi-Fi connection failed");
  }

  server.on("/", HTTP_GET, handleRoot);
  server.on("/set", HTTP_POST, handleSet);
  server.begin();
}

void loop()
{
  server.handleClient();

  uint32_t now = millis();
  if (now - lastFrame < FRAME_MS) return;

  entries[current].animation->draw(now - startTime, now - lastFrame);
  FastLED.show();
  lastFrame = now;
}
