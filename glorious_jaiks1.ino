#include <Servo.h>
#include <LiquidCrystal_I2C.h>

#define GOMB_PIN 2
#define SERVO_PIN 3
#define LED_ZOLD 4
#define LED_PIROS 5

Servo zarszerkezet;
LiquidCrystal_I2C lcd(39, 16, 2); 

void setup() {
  zarszerkezet.attach(SERVO_PIN);
  zarszerkezet.write(0); 
  
  pinMode(GOMB_PIN, INPUT_PULLUP);
  pinMode(LED_ZOLD, OUTPUT);
  pinMode(LED_PIROS, OUTPUT);
  
  lcd.init();
  lcd.backlight();
  allapotKeszenlet();
}

void loop() {
  if (digitalRead(GOMB_PIN) == LOW) {
    unsigned long megnyomasIdeje = millis(); 
    while (digitalRead(GOMB_PIN) == LOW) {
      delay(10);
    }
    
    unsigned long elengedesIdeje = millis();
    unsigned long nyomvatartasHossza = elengedesIdeje - megnyomasIdeje;

    if (nyomvatartasHossza > 1000) {
      allapotElutasit();
    } 
    else {
      allapotNyitas();
    }
    
    delay(2000);
    allapotKeszenlet();
  }
}

void allapotKeszenlet() {
  zarszerkezet.write(0);
  digitalWrite(LED_ZOLD, LOW);
  digitalWrite(LED_PIROS, HIGH); 
  lcd.clear();
  lcd.print("OKOS ZAR");
  lcd.setCursor(0, 1);
  lcd.print("Kartya varasa...");
}

void allapotNyitas() {
  lcd.clear();
  lcd.print("AZONOSITVA");
  lcd.setCursor(0, 1);
  lcd.print("ELFOGADVA");
  digitalWrite(LED_PIROS, LOW);
  digitalWrite(LED_ZOLD, HIGH); 
  zarszerkezet.write(90); 
}

void allapotElutasit() {
  lcd.clear();
  lcd.print("ISMERETLEN!");
  lcd.setCursor(0, 1);
  lcd.print("ELUTASITVA");
  
  for(int i = 0; i < 4; i++) {
    digitalWrite(LED_PIROS, HIGH);
    delay(150);
    digitalWrite(LED_PIROS, LOW);
    delay(150);
  }
}