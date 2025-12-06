/*
*   Libary um den DHT11 Sensor für Arduino zu
*   benutzen und zu verwalten
*   
*   Die Libary ist geschrieben für den
*   DHT11 RTC-Modul
*   
*   Die Libary soll mit c++ Objectorientiert arbeiten,
*   ist jedoch sehr abgespeckt, da nicht viel Funktionalität
*   darin implementiert wurde.
*   
*   Anschlüssen an den Arduino:
*   GRD  -> GRD
*   VCC  -> 5V
*   DataPin -> free decision 
*   
*/



#ifndef DHT_SENSOR_LIB_H
#define DHT_SENSOR_LIB_H

// Imports
#include <SimpleDHT.h>

class DHTSensorHandler{
    private:
        // * * Objektvariablen * * //

        // Port an welchem der Sensor Daten überträgt
        int dataPort;
        // Speichern der Daten
        float humid;
        float temperature;
        // Objekt aus der Libary
        SimpleDHT11 dht11;

        // * * private Hilfsmethoden * * //
        
        // Auslesen der Daten des Sensors
        void updateData();

    public:
        // * * Konstruktor und Destruktor * * //

        // Konstruktor (dataPort)
        DHTSensorHandler(int);

        // Destruktor
        ~DHTSensorHandler();

        // * * Instanzmethoden * * //

        // Gibt die Luftfeuchtigkeit in Prozent zurück
        float getHumidity();

        // Gibt die Temperatur in °C zurück
        float getTemperature();
};



#endif