#include <Arduino.h>
#line 1 "C:\\Users\\epost\\Documents\\Arduino\\bevattningSys\\bevattningSys.ino"
#include <dht11.h>
#include <LiquidCrystal.h>
#define soilPin 0
#define airTempHumidityPin 7
#define grnLedPin 10
#define redLedPin 9
#define displayBtn 13

#define rs 12
#define enable 11
#define db4 5
#define db5 4
#define db6 3
#define db7 2
int maxSoilMoisture = 630;
int minSoilMoisture = 200;

dht11 DHT11;
LiquidCrystal lcd(rs,enable, db4, db5, db6, db7);
int currentState = 1;
int lastBtnState = 1;

/*
100% mätnade i kranvatten ger ~630
100% mätnade i blöt jord ger 580
Torr jord ger 200

Att Göra
Lägg till display funktioner
Lägg till funktion för led (200<m<630)
Testa kod
*/

#line 34 "C:\\Users\\epost\\Documents\\Arduino\\bevattningSys\\bevattningSys.ino"
void setup();
#line 44 "C:\\Users\\epost\\Documents\\Arduino\\bevattningSys\\bevattningSys.ino"
void loop();
#line 85 "C:\\Users\\epost\\Documents\\Arduino\\bevattningSys\\bevattningSys.ino"
void printOnDisplay(float val, String title);
#line 94 "C:\\Users\\epost\\Documents\\Arduino\\bevattningSys\\bevattningSys.ino"
float soilRead();
#line 101 "C:\\Users\\epost\\Documents\\Arduino\\bevattningSys\\bevattningSys.ino"
float airHumidityRead();
#line 107 "C:\\Users\\epost\\Documents\\Arduino\\bevattningSys\\bevattningSys.ino"
float airTempRead();
#line 34 "C:\\Users\\epost\\Documents\\Arduino\\bevattningSys\\bevattningSys.ino"
void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);
  pinMode(displayBtn, INPUT_PULLUP);
  pinMode(soilPin, INPUT);
  pinMode(grnLedPin, OUTPUT);
  pinMode(redLedPin, OUTPUT);

  Serial.begin(9600);
}
void loop() {
  int displayBtnState = digitalRead(displayBtn);
  
  if (displayBtnState == 0 && lastBtnState == 1){
    
    if (currentState < 3){
      currentState += 1;
    }
    else{
      currentState = 1;
    }
    
  }
  //Serial.println(currentState);
  lastBtnState = displayBtnState;
  Serial.println(displayBtnState);
  //Display & innehälls val

  switch(currentState){
    case 1: {
      printOnDisplay(soilRead(), "Soil (%)");
    }
    case 2: {
      printOnDisplay(airHumidityRead(), "Humidity (%)");
    }
    case 3: {
      printOnDisplay(airTempRead(), "Temp (c)");
    }
  }

  //led indekation
  if ((0.32) <= soilRead()){
    digitalWrite(grnLedPin, HIGH);
    digitalWrite(redLedPin, LOW);
  } else{
    digitalWrite(grnLedPin, LOW);
    digitalWrite(redLedPin, HIGH);
  }

}

void printOnDisplay(float val, String title){
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(title);
    lcd.setCursor(0, 1);
    lcd.print((String)val);
}


float soilRead(){
  int value = analogRead(soilPin);
  float soilMoisture = ((float)value/maxSoilMoisture);
  //delay(1000);
  return soilMoisture;
}

float airHumidityRead() {
  int read = DHT11.read(airTempHumidityPin);
  float value = (float)DHT11.humidity;
  return value;
}

float airTempRead(){
  int read = DHT11.read(airTempHumidityPin);
  float value = (float)DHT11.temperature;
  return value;
}

