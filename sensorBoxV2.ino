// ============ Imports ============ //
// Imports SD Kartenleser
#include "sdHandlingLib.h"

// Import für die Echtzeituhr
#include "byteRTCLib.h"

// Import Luftfeuchtigkeitssensor
#include "DHTSensorLib.h"

// Import Baro- & Thermometer
#include "BMPSensorLib.h"

// Import Helligkeitssensor
#include "photoResLib.h"


// ============ Globale Variablen ============ //
// Konfiguration
int recordDelay = 10; // Delay im Loop in Sekunden wie oft gemessen wird
int serialPort = 9600;

// SD-Karte
SdHandler* sdCard;
int sdPortCS = 10;
String filePath = "data1.txt";

// Uhr
RTCClockHandler* clock;
bool syncOnStartup = true;

// Sensor (Luftfeuchtigkeit DHT11)
DHTSensorHandler* dhtSensor;
int dhtDataPort = 7;


// Sensor (Temperatur und Luftdruck BMP180)
BMPSensorHandler* bmpSensor;

// Sensor (Helligkeit Photozelle/Spannungsteiler)
PhotoRes* photoRes;


// Error LED
int errorLEDPort = 8;



// ============ Setup ============ //
void setup() {
  
    // Serieller Ausgang für Monitoring
    Serial.begin(serialPort);

    Serial.begin(serialPort);
    Serial.println(F("\n\n ================= Sensorbox V2 =================\n"));
    Serial.println(F("Starting Set-Up\n"));
    delay(500);

    // * * * Error LED aktivieren und Testen * * * // 
    pinMode(errorLEDPort,OUTPUT);
    digitalWrite(errorLEDPort,HIGH);
    delay(500);
    digitalWrite(errorLEDPort,LOW);
    delay(300);
    digitalWrite(errorLEDPort,HIGH);
    delay(100);
    digitalWrite(errorLEDPort,LOW);



    // * * * SD Card Initialization * * * //
    Serial.println(F("initialize: SD-Card")); 
    // Initialisieren
    sdCard = new SdHandler(sdPortCS, serialPort, filePath, errorLEDPort); 
    delay(100);
    
    // Headderzeile auf Karte schreiben
    String headderString = F("\n==============================\nNew measurement:\nDateTime; temperature(°C); pressure(hPa); humidity(%); lightValue(raw)");
    bool error = sdCard->println(headderString);
    delay(200);
    // Fehler abfangen    
    if (error){
        Serial.println(F("* * * Error writing on the SD-Card... * * *"));
        while(true){
            blinkLED(errorLEDPort);                   
        }
    }    

    // * * * Uhr einrichten * * * //
    Serial.println(F("initialize: RTC-Clock"));
    clock = new RTCClockHandler(syncOnStartup, serialPort);
    delay(100);

    // * * * Baro-/Thermometer einrichten * * * //
    Serial.println(F("initialize: BMP-Temp/Pres Sensor"));
    bmpSensor = new BMPSensorHandler();
    delay(100);

    // * * * Luftfeuchtigkeitssensor einrichten * * * //
    Serial.println(F("initialize: DHT-Humid-Sensor"));
    dhtSensor = new DHTSensorHandler(dhtDataPort);
    delay(100);

    // * * * Helligkeitssensor einrichten * * * //
    Serial.println(F("initialize: Photo-Cell"));
    photoRes = new PhotoRes();
    delay(500);
    

    Serial.println(F("All Objects initialized\n"));
    
}


// ============ Mess-Loop ============ //
void loop() {

    Serial.println(F("\n... Loop Begining ..."));

    // * * * Daten einlesen * * * // 

    // Zeit nehmen und speichern
    String timeStamp = clock->getTime();

    // Sensordaten (BMP180) speichern
    float temperature = bmpSensor->getTemperature();
    float pressure = bmpSensor->getPressure();

    // Sensordaten (DHT11) speichern
    float humidity = dhtSensor->getHumidity();

    // Sensordaten (Photo-Cell) speichern
    int lightValue = photoRes->getLightValue();


    // * * * Daten bearbeiten und zum speichern vorbereiten * * * // 
    // Daten Zahlen formatieren
    pressure = pressure/100;

    // String zusammensetzten
    String dataString = "";
    dataString += timeStamp;
    dataString += ";";
    dataString += String(temperature);
    dataString += ";";
    dataString += String(pressure);
    dataString += ";";
    dataString += String(humidity);
    dataString += ";";
    dataString += String(lightValue);


    // Monitoring der abzuspeichernden Daten
    Serial.print(F("Datastring concatinated: "));
    Serial.println(dataString);



    // * * * Daten auf SD-Karte schreiben * * * // 
    bool errorSaving = sdCard->println(dataString);

    // Fehlerfall 
    if (errorSaving){
        Serial.println(F("Saving on SD-Card failed"));
        while(true){
            blinkLED(errorLEDPort);
        };
    }



    // * * * Delay zwischen den Messungen * * * // 
    Serial.println(F("... Loop End ..."));
    delay(recordDelay * 1000);
}


// ============ Hilfsmethoden ============ //
// Bestimmte LED einfach einmal blinken lassen
void blinkLED(int portLED){
    digitalWrite(portLED,HIGH);
    delay(500);
    digitalWrite(portLED,LOW);
    delay(500);
}

