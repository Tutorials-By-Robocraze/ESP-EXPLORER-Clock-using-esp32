#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <WiFi.h>
#include <time.h>

// Replace with your network credentials
const char* ssid = "your-SSID";
const char* password = "your-PASSWORD";

// Initialize the LCD, set the LCD address to 0x27 for a 16x2 LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
// Start the Serial communication
Serial.begin(115200);

// Initialize the LCD
lcd.begin(16, 2);
lcd.backlight();
lcd.setCursor(0, 0);
lcd.print("Connecting to WiFi");

// Connect to Wi-Fi
WiFi.begin(ssid, password);
while (WiFi.status() != WL_CONNECTED) {
delay(1000);
Serial.println("Connecting to WiFi...");
lcd.setCursor(0, 1);
lcd.print(".");
}

lcd.clear();
lcd.setCursor(0, 0);
lcd.print("WiFi Connected!");

// Configure time
configTime(0, 0, "pool.ntp.org", "time.nist.gov"); // UTC timezone

// Wait until time is set
struct tm timeinfo;
if(!getLocalTime(&timeinfo)){
lcd.setCursor(0, 1);
lcd.print("Failed to get time");
return;
}
}

void loop() {
// Get current time
struct tm timeinfo;
if(!getLocalTime(&timeinfo)){
Serial.println("Failed to obtain time");
return;
}

// Format the time and display it on the LCD
char timeStr[16];
strftime(timeStr, sizeof(timeStr), "%H:%M:%S", &timeinfo);
lcd.setCursor(0, 0);
lcd.print("Time: ");
lcd.print(timeStr);

// Format the date and display it on the LCD
char dateStr[16];
strftime(dateStr, sizeof(dateStr), "%d-%m-%Y", &timeinfo);
lcd.setCursor(0, 1);
lcd.print("Date: ");
lcd.print(dateStr);

delay(1000); // Update every second
}