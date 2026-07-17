#define BLYNK_TEMPLATE_ID   "TMPL6VyXonInr"
#define BLYNK_TEMPLATE_NAME "SmartSpace"
#define BLYNK_AUTH_TOKEN    "UAg7moQGuvKpZx6-AQvxTK3ne-F1lDEK"

#define BLYNK_PRINT Serial
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

char auth[] = BLYNK_AUTH_TOKEN;

// masukkan nama hotspot phone & password anda di sini
char ssid[] = "POCO X6 Pro 5G";
char pass[] = "1234567890";

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

#define PIR_PIN 14
#define BUZZER_PIN 13

int isBooked = 0; // 0 = Kosong, 1 = Ditempah

// Mengambil data butang Booking dari Apps Phone (Virtual Pin V1)
BLYNK_WRITE(V1) {
  isBooked = param.asInt();
}

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    for(;;);
  }
  
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 20);
  display.println("Connecting WiFi...");
  display.display();

  // Menyambung ke WiFi & Blynk
  Blynk.begin(auth, ssid, pass);
}

void loop() {
  Blynk.run();
  int presence = digitalRead(PIR_PIN);

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("SMARTSPACE IoT");
  display.println("---------------------");
  
  display.setTextSize(2);
  display.setCursor(0, 25);

  if (isBooked == 0) {
    // SITUASI 1: Bilik belum di-book
    display.println("VACANT");
    display.setTextSize(1);
    display.setCursor(0, 50);
    display.println("Status: Ready to Book");
    digitalWrite(BUZZER_PIN, LOW);
    
    // Hantar status ke app phone yang bilik kosong
    Blynk.virtualWrite(V2, "ROOM VACANT");
  } 
  else {
    // SITUASI 2: Bilik dah di-book (isBooked == 1)
    if (presence == HIGH) {
      display.println("OCCUPIED");
      display.setTextSize(1);
      display.setCursor(0, 50);
      display.println("Presence: VERIFIED");
      
      // Hantar status ke app phone (Virtual Pin V2)
      Blynk.virtualWrite(V2, "USER PRESENT");
      digitalWrite(BUZZER_PIN, LOW);
    } else {
      display.println("BOOKED");
      display.setTextSize(1);
      display.setCursor(0, 50);
      display.println("Presence: WAITING...");
      
      // Hantar status ke app phone
      Blynk.virtualWrite(V2, "NO USER DETECTED");
      
      // Bunyi beep amaran pendek sebab bilik dah book tapi orang tak masuk lagi
      digitalWrite(BUZZER_PIN, HIGH);
      delay(100);
      digitalWrite(BUZZER_PIN, LOW);
    }
  }
  display.display();
  delay(500);
}
