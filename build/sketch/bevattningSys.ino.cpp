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
int lastState = 3;
int lastBtnState = 1;

float soilMoisture = 0;
float airHumidity = 0;
float airTemp = 0;

float previousSoilMoisture = 0;
float previousAirHumidity = 0;
float previousAirTemp = 0;

/*
100% mätnade i kranvatten ger ~630
100% mätnade i blöt jord ger 580
Torr jord ger 200

Att Göra
Testa kod
*/

#line 41 "C:\\Users\\epost\\Documents\\Arduino\\bevattningSys\\bevattningSys.ino"
void setup();
#line 48 "C:\\Users\\epost\\Documents\\Arduino\\bevattningSys\\bevattningSys.ino"
void loop();
#line 69 "C:\\Users\\epost\\Documents\\Arduino\\bevattningSys\\bevattningSys.ino"
void displayData(int currentState, int lastState);
#line 95 "C:\\Users\\epost\\Documents\\Arduino\\bevattningSys\\bevattningSys.ino"
void ledIndicator(float soilmoisture);
#line 105 "C:\\Users\\epost\\Documents\\Arduino\\bevattningSys\\bevattningSys.ino"
void printOnDisplay(float val, String title);
#line 114 "C:\\Users\\epost\\Documents\\Arduino\\bevattningSys\\bevattningSys.ino"
float soilRead();
#line 121 "C:\\Users\\epost\\Documents\\Arduino\\bevattningSys\\bevattningSys.ino"
float airHumidityRead();
#line 127 "C:\\Users\\epost\\Documents\\Arduino\\bevattningSys\\bevattningSys.ino"
float airTempRead();
#line 41 "C:\\Users\\epost\\Documents\\Arduino\\bevattningSys\\bevattningSys.ino"
void setup() {
	lcd.begin(16, 2);
	pinMode(displayBtn, INPUT_PULLUP);
	pinMode(soilPin, INPUT);
	pinMode(grnLedPin, OUTPUT);
	pinMode(redLedPin, OUTPUT);
}
void loop() {
	int displayBtnState = digitalRead(displayBtn);
	lastState = currentState;
	if (displayBtnState == 0 && lastBtnState == 1){
		if (currentState < 3){
		currentState += 1;
		}
		else{
		currentState = 1;
		}
  	}
	
	lastBtnState = displayBtnState;
	
	//Display val
	displayData(currentState, lastState);
	
	//led Indication
	ledIndicator(soilRead());
}

void displayData(int currentState, int lastState){ // egen funktion för bättre läsbarhet
	switch(currentState){
		case 1: {
			soilMoisture = soilRead();
			if (soilMoisture != previousSoilMoisture || currentState != lastState){
				printOnDisplay(soilMoisture, "Soil (%)");
			}
			previousSoilMoisture = soilMoisture;
		}
		case 2: {
			airHumidity = airHumidityRead();
			if (airHumidity != previousAirHumidity || currentState != lastState){
				printOnDisplay(airHumidity, "Humidity (%)");
			}
			previousAirHumidity = airHumidity;
		}
		case 3: {
			airTemp = airTempRead();
			if (airTemp != previousAirTemp || currentState != lastState){
				printOnDisplay(airTemp, "Temp (c)");
			}
			previousAirTemp = airTemp;
		}
	}
}

void ledIndicator(float soilmoisture){ // egen funktion för bättre läsbarhet
	if ((float)(minSoilMoisture/maxSoilMoisture) <= soilmoisture){ // Variabler för logik istället för hårdkodning (blir ungefär 200/630 = ~32%)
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

