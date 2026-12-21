#include <WiFi.h>
#include <WebServer.h>

// The ESP32 makes its own network so your phone can view the results
const char* AP_SSID = "ESP32-Auditor-Ishmael";
const char* AP_PASS = "auditor2026";   // at least 8 characters

WebServer server(80);

#define MAXN 40
int netCount = 0;
String g_ssid[MAXN], g_enc[MAXN], g_status[MAXN], g_cls[MAXN];
int g_rssi[MAXN];
unsigned long lastScan = 0;

String encName(wifi_auth_mode_t e) {
  switch (e) {
    case WIFI_AUTH_OPEN: return "OPEN";
    case WIFI_AUTH_WEP: return "WEP";
    case WIFI_AUTH_WPA_PSK: return "WPA";
    case WIFI_AUTH_WPA2_PSK: return "WPA2";
    case WIFI_AUTH_WPA_WPA2_PSK: return "WPA/WPA2";
    case WIFI_AUTH_WPA2_ENTERPRISE: return "WPA2-ENT";
    case WIFI_AUTH_WPA3_PSK: return "WPA3";
    case WIFI_AUTH_WPA2_WPA3_PSK: return "WPA2/WPA3";
    default: return "UNKNOWN";
  }
}

void doScan() {
  int n = WiFi.scanNetworks();
  if (n > MAXN) n = MAXN;
  netCount = n;

  Serial.println("\n=== Wi-Fi Security Audit ===");
  Serial.print("Networks found: "); Serial.println(n);

  for (int i = 0; i < n; i++) {
    wifi_auth_mode_t enc = (wifi_auth_mode_t)WiFi.encryptionType(i);
    g_ssid[i] = WiFi.SSID(i);
    g_rssi[i] = WiFi.RSSI(i);
    g_enc[i]  = encName(enc);
    if (enc == WIFI_AUTH_OPEN)      { g_cls[i] = "danger"; g_status[i] = "DANGER - no password"; }
    else if (enc == WIFI_AUTH_WEP)  { g_cls[i] = "danger"; g_status[i] = "DANGER - weak WEP"; }
    else                            { g_cls[i] = "safe";   g_status[i] = "SAFE"; }
  }

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      if (j != i && g_ssid[i].length() > 0 &&
          g_ssid[j] == g_ssid[i] && g_enc[j] != g_enc[i]) {
        g_cls[i] = "warn"; g_status[i] = "WARNING - possible evil twin";
      }
    }
  }

  for (int i = 0; i < n; i++) {
    Serial.print(g_status[i]); Serial.print(" | ");
    Serial.print(g_ssid[i].length() ? g_ssid[i] : String("(hidden)"));
    Serial.print(" | "); Serial.print(g_enc[i]);
    Serial.print(" | "); Serial.print(g_rssi[i]); Serial.println(" dBm");
  }
  WiFi.scanDelete();
}

void handleRoot() {
  String h = "<!DOCTYPE html><html><head><meta name='viewport' content='width=device-width,initial-scale=1'>";
  h += "<meta http-equiv='refresh' content='15'><title>ESP32 Wi-Fi Security Auditor</title><style>";
  h += "body{font-family:sans-serif;margin:16px;background:#111;color:#eee}h1{font-size:20px}";
  h += "table{width:100%;border-collapse:collapse}td,th{padding:8px;text-align:left;border-bottom:1px solid #333;font-size:14px}";
  h += ".danger{color:#ff5555;font-weight:bold}.safe{color:#55ff99}.warn{color:#ffcc33;font-weight:bold}.dot{font-size:18px}";
  h += "</style></head><body><h1>ESP32 Wi-Fi Security Auditor</h1>";
  h += "<p>Created by Ishmael &middot; Networks found: " + String(netCount) + "</p>";
  h += "<table><tr><th></th><th>Network (SSID)</th><th>Security</th><th>Signal</th><th>Status</th></tr>";
  for (int i = 0; i < netCount; i++) {
    String dot = g_cls[i] == "danger" ? "&#128308;" : (g_cls[i] == "warn" ? "&#128993;" : "&#128994;");
    h += "<tr><td class='dot'>" + dot + "</td><td>" + (g_ssid[i].length() ? g_ssid[i] : String("(hidden)")) + "</td>";
    h += "<td>" + g_enc[i] + "</td><td>" + String(g_rssi[i]) + " dBm</td>";
    h += "<td class='" + g_cls[i] + "'>" + g_status[i] + "</td></tr>";
  }
  h += "</table><p style='color:#888;font-size:12px'>Refreshes every 15s. This device only listens; it never connects to any network.</p></body></html>";
  server.send(200, "text/html", h);
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_AP_STA);            // access point + scanning
  WiFi.softAP(AP_SSID, AP_PASS);
  Serial.print("Auditor ready. Join '"); Serial.print(AP_SSID);
  Serial.print("' and open http://"); Serial.println(WiFi.softAPIP());
  server.on("/", handleRoot);
  server.begin();
  doScan();
}

void loop() {
  server.handleClient();
  if (millis() - lastScan > 15000) { doScan(); lastScan = millis(); }
}
