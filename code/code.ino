#include <Adafruit_ST7735.h>
#include <Adafruit_ST7789.h>
#include <Adafruit_ST7796S.h>
#include <Adafruit_ST77xx.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

#define buttonPin 18

int counter = 0;

const char* ssid     = "HackTheNorth";
const char* password = "HTN2025!";

const char* apiKey = "INDH7BWDWUDVW9TN";
const char* symbol = "OPEN";

String serverName = String("https://www.alphavantage.co/query?function=GLOBAL_QUOTE&symbol=") 
                    + symbol 
                    + "&apikey=" 
                    + apiKey;

Adafruit_ST7735 tft = Adafruit_ST7735(17, 4, 2, 15, 16);

void setup() {
  Serial.begin(115200);
  tft.initR(INITR_BLACKTAB);
  tft.setRotation(1);
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextWrap(false);
  tft.setTextSize(1);
  tft.setCursor(0, 0);
  tft.setTextColor(ST77XX_WHITE);
  tft.println("TFT Initialized!");

  delay(1000);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" connected!");
}

void loop() 
{
  counter++;
  delay(500);
  
}

void sendrequest()
{
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverName);
    int httpResponseCode = http.GET();

    if (httpResponseCode > 0) {
      String payload = http.getString();

      StaticJsonDocument<1024> doc; 
      auto err = deserializeJson(doc, payload);
      if (!err) {
        const char* priceString   = doc["Global Quote"]["05. price"];
        const char* changeString  = doc["Global Quote"]["09. change"];
        const char* percentString = doc["Global Quote"]["10. change percent"];

        if (priceString && changeString && percentString) {
          Serial.print(symbol);
          Serial.print(" price: $");
          Serial.print(priceString);

          Serial.print("  Change: ");
          Serial.print(changeString);

          Serial.print(" (");
          Serial.print(percentString);
          Serial.println(")");

          tft.fillScreen(ST77XX_BLACK);
          tft.setCursor(0, 0);
          tft.setTextSize(2);
          tft.setTextColor(ST77XX_WHITE);
          tft.print(symbol);
          tft.print(": $");
          tft.println(priceString);

          float changeVal = atof(changeString);
          if (changeVal >= 0) {
            tft.setTextColor(ST77XX_GREEN);
          } else {
            tft.setTextColor(ST77XX_RED);
          }
          tft.print(changeString);
          tft.print(" (");
          tft.print(percentString);
          tft.println(")");
        } else {
        }
      } else {
      }
    } else {
    }
    http.end();
  } else {
  }
}
