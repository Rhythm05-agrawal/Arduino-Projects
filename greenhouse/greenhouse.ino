#include <DHT11.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

DHT11 dht11(2);  
LiquidCrystal_I2C lcd(0x27, 16, 2); 

void setup() {
  pinMode(4, INPUT);   // LDR
  pinMode(13, OUTPUT); // red
  pinMode(12, OUTPUT); // green
  pinMode(11, OUTPUT); // blue

  pinMode(3, INPUT);   // Rain sensor
  pinMode(10, OUTPUT); // Buzzer

  lcd.init();
  lcd.backlight();
}
void loop() {
  int temp = 0;
  int humid = 0;
  int result = dht11.readTemperatureHumidity(temp, humid);
  lcd.setCursor(0, 0);
  if (digitalRead(4) == LOW) {
    lcd.print("Day ");
  } else {
    lcd.print("Night");
    // RGB white for night
    digitalWrite(13, HIGH);
    digitalWrite(12, HIGH);
    digitalWrite(11, HIGH);
  }
  if (digitalRead(3) == HIGH) {
    lcd.print("  Rain   ");
    digitalWrite(10, HIGH);
  } else {
    lcd.print("  No Rain");
    digitalWrite(10, LOW);
  }
  if (result == 0) {
    lcd.setCursor(0, 1);
    lcd.print(temp);
    lcd.print((char)223);  // ° symbol
    lcd.print("C  ");
    lcd.print(humid);
    lcd.print("%   ");

    if (digitalRead(4) == LOW) {
      if (temp < 25) {
        digitalWrite(13, LOW);
        digitalWrite(12, LOW);
        digitalWrite(11, HIGH);  // blue
      } else if (temp > 35) {
        digitalWrite(13, HIGH);    // red
        digitalWrite(12, LOW);
        digitalWrite(11, LOW); 
      } else {
        digitalWrite(13, LOW);
        digitalWrite(12, HIGH);   // green
        digitalWrite(11, LOW);  
      }
    }
  } else {
    lcd.setCursor(0, 1);
    lcd.print("Sensor Error    ");
  }
  delay(1000);
}
