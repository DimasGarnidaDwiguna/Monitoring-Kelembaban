
#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "DHTesp.h"

#define FAN 5
#define BUZZ 4
#define LED 2
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

DHTesp dht;
LiquidCrystal_I2C lcd(0x27,16,2);
Adafruit_SSD1306 oled(SCREEN_WIDTH,SCREEN_HEIGHT,&Wire,-1);

const char* ssid="Wokwi-GUEST";
const char* pass="";
String apiKey="REPLACE_KEY";

float p1=0,p2=0;

void setup(){
 Serial.begin(115200);
 pinMode(FAN,OUTPUT); pinMode(BUZZ,OUTPUT); pinMode(LED,OUTPUT);
 dht.setup(15,DHTesp::DHT22);
 lcd.init(); lcd.backlight();
 oled.begin(SSD1306_SWITCHCAPVCC,0x3C);
 oled.clearDisplay(); oled.setTextSize(1); oled.setTextColor(SSD1306_WHITE);
 WiFi.begin(ssid,pass);
 while(WiFi.status()!=WL_CONNECTED){delay(300);}
}

void loop(){
 TempAndHumidity x=dht.getTempAndHumidity();
 float h=x.humidity,t=x.temperature;
 bool rising=(p1<p2 && p2<h);
 bool alert=(h>75 || rising);

 digitalWrite(FAN,alert);
 digitalWrite(LED,alert);
 digitalWrite(BUZZ,h>80);

 lcd.clear();
 lcd.setCursor(0,0); lcd.print("Hum:"); lcd.print(h,1);
 lcd.setCursor(0,1); lcd.print(alert?"ALERT ":"SAFE "); lcd.print(t,1);

 oled.clearDisplay();
 oled.setCursor(0,0);
 oled.print("Humidity: "); oled.println(h,1);
 oled.print("Temp: "); oled.println(t,1);
 oled.print("Status: "); oled.println(alert?"ALERT":"SAFE");
 if(rising) oled.println("Trend Rising");
 oled.display();

 if(WiFi.status()==WL_CONNECTED && apiKey!="REPLACE_KEY"){
   HTTPClient http;
   String url="https://api.thingspeak.com/update?api_key="+apiKey+"&field1="+String(h,1)+"&field2="+String(t,1);
   http.begin(url); http.GET(); http.end();
 }

 p1=p2; p2=h;
 delay(15000);
}
