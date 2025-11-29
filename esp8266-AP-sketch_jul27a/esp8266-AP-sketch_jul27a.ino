#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// Define the SSID and password for your Access Point
const char *AP_SSID = "ESP8266_AP";
const char *AP_PASSWORD = "your_password"; // Choose a strong password

// Create a web server object on port 80
ESP8266WebServer webServer(80);

// Function to handle requests to the root URL "/"
void handleRoot() {
  String html = "<html><body><h1>Hello from ESP8266!</h1>";
  html += "<p>This is a simple web server running in Access Point mode.</p>";
  html += "</body></html>";
  webServer.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  Serial.println("\nStarting Access Point...");

  // Set the ESP8266 to Access Point mode
  WiFi.mode(WIFI_AP);

  // Configure and start the Access Point
  WiFi.softAP(AP_SSID, AP_PASSWORD);

  // Print the IP address of the Access Point
  Serial.print("Access Point IP address: ");
  Serial.println(WiFi.softAPIP());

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