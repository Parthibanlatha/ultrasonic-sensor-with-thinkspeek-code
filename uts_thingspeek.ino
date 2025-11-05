#include <WiFi.h>
#include <ThingSpeak.h>

#define TRIG_PIN 5
#define ECHO_PIN 18

char SSID[] = "Airtel_Parthiban";
char PASS[] = "Weldnut@313*n37";
char API[] = "TKERNXXAORUF1W22";
unsigned long channelID = 3140052;

WiFiClient client;

void setup()
{
  Serial.begin(115200);
  
  WiFi.begin(SSID, PASS);
  ThingSpeak.begin(client);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void loop()
{
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

   long duration = pulseIn(ECHO_PIN, HIGH);

  // Calculate distance in cm
  float distance = duration * 0.034 / 2;
  float distance_m = distance / 100.0;



  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");
  Serial.print(distance_m, 2); // 2 decimal places
  Serial.println(" meters");


  //delay(500);
  //int hum = dht.readHumidity();
  //float temp = dht.readTemperature();
  //int data = random(0, 1023);
  
  ThingSpeak.writeField(channelID, 1, distance, API);
  ThingSpeak.writeField(channelID, 2, distance_m,  API);
}
