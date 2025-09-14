#include <Adafruit_ST7735.h>
#include <Adafruit_ST7789.h>
#include <Adafruit_ST7796S.h>
#include <Adafruit_ST77xx.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

const char* ssid     = "HackTheNorth";
const char* password = "";

const char* apiKey = ""; 
String symbol = "DIS";
String finalString = "";

uint16_t tempWidth;
uint16_t tempHeight;
int16_t tempOne;
int16_t tempTwo;
int xCoord;

Adafruit_ST7735 tft = Adafruit_ST7735(17, 4, 2, 15, 16);

String finnHubURL(String sym) {
  return String("https://finnhub.io/api/v1/quote?symbol=") + sym + "&token=" + apiKey;
}

void setup() {
  Serial.begin(115200);
  tft.initR(INITR_BLACKTAB);
  tft.setRotation(1);
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextWrap(false);
  tft.setTextSize(2);
  tft.setCursor(0, 0);
  tft.setTextColor(ST77XX_WHITE);
  tft.println("tft init");
  
  delay(1000);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" connected!");
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String serverName = finnHubURL(symbol);
    http.begin(serverName);
    int httpResponseCode = http.GET();

    if (httpResponseCode > 0) {
      String payload = http.getString();
      Serial.println(payload); 

      StaticJsonDocument<256> doc;
      auto err = deserializeJson(doc, payload);
      if (!err) {
        float currentPrice = doc["c"];   
        float prevClose    = doc["pc"];  

        float change = currentPrice - prevClose;
        float pctChange = 0;
        if (prevClose != 0) {
          pctChange = (change / prevClose) * 100.0;
        }

        char priceBuf[20];
        char changeBuf[20];
        char pctBuf[20];
        dtostrf(currentPrice, 0, 2, priceBuf);
        dtostrf(change, 0, 2, changeBuf);
        dtostrf(pctChange, 0, 2, pctBuf);

        Serial.print(symbol);
        Serial.print(" price: $");
        Serial.print(priceBuf);
        Serial.print("  Change: ");
        Serial.print(changeBuf);
        Serial.print(" (");
        Serial.print(pctBuf);
        Serial.println("%)");

        tft.fillScreen(ST77XX_BLACK);
        tft.setCursor(40, 10);
        tft.setTextSize(2);
        tft.setTextColor(ST77XX_WHITE);
        
        tft.getTextBounds("DISNEY", 0, 0, &tempOne, &tempTwo, &tempWidth, &tempHeight);
        xCoord = (160 - tempWidth) / 2;
        tft.setCursor(xCoord, 10);
        tft.print("DISNEY");
        tft.setCursor(30,40);
        tft.print("$");
        tft.getTextBounds(priceBuf, 0, 0, &tempOne, &tempTwo, &tempWidth, &tempHeight);
        xCoord = (160 - tempWidth) / 2;
        tft.setCursor(xCoord, 40);
        tft.println(priceBuf);

        if (change >= 0) {
          tft.setTextColor(ST77XX_GREEN);
          tft.setCursor(0,100);
          tft.setTextSize(1);
          tft.write("Yes! The new movie has been released!");
        } else {
          tft.setTextColor(ST77XX_RED);
          tft.setCursor(5,100);
          tft.setTextSize(1);
          tft.println("No, the new movie has not ");
          tft.write("been released");

        }
        tft.setTextSize(1);

        tft.setCursor(35,80);
        tft.print(changeBuf);
        tft.print(" (");
        tft.print(pctBuf);
        tft.println("%)");
      } else {
        Serial.print("JSON parse error: ");
        Serial.println(err.c_str());
      }
    } else {
      Serial.print("Error on HTTP request: ");
      Serial.println(httpResponseCode);
    }
    http.end();
  } else {
    Serial.println("WiFi disconnected");
  }

  delay(60000); 
}
