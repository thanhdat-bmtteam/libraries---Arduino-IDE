
// Fill-in information from your Blynk Template here
#define BLYNK_TEMPLATE_ID       "TMPL6rWPdhH3v"
#define BLYNK_DEVICE_NAME       "XE QUAN TRAC"

#define BLYNK_FIRMWARE_VERSION        "0.1.0"

#define BLYNK_PRINT Serial
//#define BLYNK_DEBUG

#define APP_DEBUG

// Uncomment your board, or configure a custom board in Settings.h
//#define USE_WROVER_BOARD
//#define USE_TTGO_T7
//#define USE_ESP32C3_DEV_MODULE
//#define USE_ESP32S2_DEV_KIT

#include "BlynkEdgent.h"
#include "DHT.h"
#define DHTPIN 25
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);
#define MQ2 34
#define MQ135 36
#define MQ8 32
#define MQ7 35
#define MQ136 39
float CH4, CO2, H2, CO, H2S;
boolean a=0,b=0,c=0,d=0,e=0,f=0;
int x;
#include <Servo.h> 
Servo myservo; 


void setup()
{
  Serial.begin(115200);
  delay(100);
  BlynkEdgent.begin();
  dht.begin();
  pinMode(MQ2, INPUT);
  pinMode(MQ135, INPUT);
  pinMode(MQ8, INPUT);
  pinMode(MQ7, INPUT);
  pinMode(MQ136, INPUT);
  x=45;
  myservo.attach(26);
  myservo.write(x);
}

BLYNK_WRITE(V8)
{
 x = param.asInt();
}

void loop() 
{
 BlynkEdgent.run();
 CH4 = analogRead(MQ2);
 CO2 = analogRead(MQ135);
 H2 = analogRead(MQ8);
 CO = analogRead(MQ7);
 H2S = analogRead(MQ136);
 float h = dht.readHumidity();
 float t = dht.readTemperature();
 Blynk.virtualWrite(V0, abs(map(CH4,650,4095,0,100)));
 Blynk.virtualWrite(V1, abs(map(CO2,400,4095,0,100)));
 Blynk.virtualWrite(V2, H2/100);
 Blynk.virtualWrite(V3, CO/100000);
 Blynk.virtualWrite(V4, H2S/1000000);
 Blynk.virtualWrite(V5, t);
 if (x>=0)
 {
  while(1)
  {
   myservo.write(x);
   break;
  }
 }
}

