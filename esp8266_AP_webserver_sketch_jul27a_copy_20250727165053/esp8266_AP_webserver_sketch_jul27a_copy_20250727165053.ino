#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// Define the SSID and password for your Access Point
const char *AP_SSID = "Work at JHU";
const char *AP_PASSWORD = "1492"; // Choose a strong password
IPAddress local_ip(10,9,8,7);
IPAddress gateway(10,9,8,1);
IPAddress subnet(255,255,255,0);

// Create a web server object on port 80
ESP8266WebServer webServer(80);

// Function to handle requests to the root URL "/"
void handleRoot() {
  String html = "<html><body><h1>Come Work at JHU!</h1>";
  html += "<p>Prefer PhD, Masters works too, contact me to discuss teaching at JHU.</p>";
  html += "</body></html>";
  webServer.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  Serial.println("\nStarting Access Point...");

  // Set the ESP8266 to Access Point mode
  WiFi.mode(WIFI_AP);
  

  // Configure and start the Access Point
  WiFi.softAP("JHU", AP_PASSWORD);
  WiFi.softAPConfig(local_ip, gateway, subnet);

  // Print the IP address of the Access Point
  Serial.print("Access Point IP address: ");
  Serial.println(WiFi.softAPIP());
  Serial.println("Set AP SSID to: " + String(AP_SSID));

  // Define the handler for the root URL
  webServer.on("/", handleRoot);

  // Start the web server
  webServer.begin();
  Serial.println("Web server started.");
}

void loop() {
  // Handle incoming client requests
  webServer.handleClient();
}