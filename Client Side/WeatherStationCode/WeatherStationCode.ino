#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <time.h>
#include "WiFi-Info.h"
#include "AirQuality.h"
#include "ClientData.h"

JsonDocument AQI_Data;
char formatted_Data[512];

const char* lambdaURL = "https://o5luracodm4ltsmiqkmpj7uk4y0ydqeq.lambda-url.us-east-2.on.aws/";
float airQualityData[3];

time_t now;
struct tm timeinfo;

unsigned long total_micros = micros();
unsigned long fractional_micros = total_micros % 1000000;

char dateTimeISO[40];
String timeStamp;

void setup() {
  // Serial startup
  Serial.begin(115200);
  initSPS();

  //Setting up built in led
  pinMode(LED_BUILTIN, OUTPUT);

  //Connecting to wifi
  Serial.println("Connecting");
  WiFi.begin(ssid, password);
  while(WiFi.status() != WL_CONNECTED){
    delay(100);
    Serial.print(".");
  }
  Serial.println("Connected");
  configTime(0, 0, ntpServer, ntpServer);

  time_t now = time(nullptr);
  while (now < 8 * 3600 * 2) {
    delay(500);
    now = time(nullptr);
  }
  
}

void loop() {
  time(&now);
  gmtime_r(&now, &timeinfo);

  total_micros = micros();
  fractional_micros = total_micros % 1000000;

  snprintf(dateTimeISO, sizeof(dateTimeISO), "%04d-%02d-%02dT%02d:%02d:%02d.%06lu+00:00",
         timeinfo.tm_year + 1900, 
         timeinfo.tm_mon + 1, 
         timeinfo.tm_mday, 
         timeinfo.tm_hour, 
         timeinfo.tm_min, 
         timeinfo.tm_sec,
         fractional_micros);
         
  timeStamp = String(dateTimeISO);

  Serial.println("Time is: " + timeStamp);

  total_micros = micros();
  fractional_micros = total_micros % 1000000;
  
  bool failed = false;
  getAirQualityData(airQualityData);
  Serial.print("PM2.5: ");      Serial.println(airQualityData[0]);
  Serial.print("PM10: ");       Serial.println(airQualityData[1]);
  Serial.print("Current AQI: "); Serial.println(airQualityData[2]);
 
  AQI_Data.clear();
  
  AQI_Data["pm2p5"] = airQualityData[0];
  AQI_Data["pm10p0"] = airQualityData[1];
  AQI_Data["AQI"] = airQualityData[2];
  AQI_Data["time"] = timeStamp;

  if(airQualityData[0] == -1 || airQualityData[1] == -1){
    failed = true;
    Serial.println("Reading failed not posting");
  }

  AQI_Data["devID"] = devID;
  AQI_Data["secKey"] = secKey;

  serializeJson(AQI_Data, formatted_Data);
  
  if (WiFi.status() == WL_CONNECTED && !failed) {
    WiFiClientSecure client;
    HTTPClient http;
    
    client.setInsecure();

    Serial.println("Creating http socket connection");
    if(http.begin(client, lambdaURL)){
      http.addHeader("Content-Type", "application/json");

      Serial.print("Sending Data: ");
      Serial.println(formatted_Data);
      int httpResponseCode = http.POST(formatted_Data);

      if (httpResponseCode > 0) {
        Serial.print("HTTP Success Code: ");
        Serial.println(httpResponseCode);
        for(int i = 0; i<11; i++){
            digitalWrite(LED_BUILTIN, i%2);
            delay(100);
        }
        String response = http.getString();
        Serial.print("Server Response: ");
        Serial.println(response);
      } else {
        Serial.print("Network Error Code: ");
        Serial.println(httpResponseCode);
      }

      http.end();
    }else {
      Serial.println("Unable to connect to the server host.");
    }
  }else if(!failed){
      Serial.println("WiFi disconnected");
  }  

  delay(10000);

}
