//Sesuaikan dengan akun BLYNK
#define BLYNK_TEMPLATE_ID "TMPL6Ga96xxx"
#define BLYNK_TEMPLATE_NAME "Fire Alert"
#define BLYNK_AUTH_TOKEN "y7QDDPxI3_3r71GDfHC7j0h1yeV9vxxx"
#define BLYNK_PRINT Serial  

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "a";     
char pass[] = "wwwwwwww";    

// Penyesuaian Pin ESP32 
#define flame 34
#define Beep 18
#define relay 19

BlynkTimer timer;

void checkFire() {
  int val = analogRead(flame);
  Serial.print("Nilai Sensor: ");
  Serial.println(val);

  if (val >= 500) {
    digitalWrite(Beep, HIGH);
    digitalWrite(relay, HIGH);
    Blynk.logEvent("flame_alert", "TERDETEKSI API ! SISTEM MENYALAKAN POMPA ...");
  } else {
    digitalWrite(Beep, LOW);
    digitalWrite(relay, LOW);
  }
}

void setup() {
  Serial.begin(115200);
  
  pinMode(Beep, OUTPUT);
  pinMode(relay, OUTPUT);
  pinMode(flame, INPUT);

  Blynk.begin(auth, ssid, pass);
  timer.setInterval(1000L, checkFire); 
}

void loop() {
  Blynk.run();
  timer.run();
}