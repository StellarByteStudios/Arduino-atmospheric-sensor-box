/*
*   Libary um einen Temperatur und Luftdrucksensor 
*   für Arduino zu benutzen und zu verwalten
*   
*   Die Libary ist geschrieben für den 
*   BMP180
*   
*   Die Libary soll mit c++ Objectorientiert arbeiten,
*   sodass das ganze Handling von Abspeicherungen in
*   ein entsprechendes Objekt abstrahiert wird.
*
*   Code wurde großteils von einem Git-Hub Repo
*   von Remy Sharps übernommen:
*   https://github.com/remy/arduino/blob/master/barometre/barometre.ino
*   
*   Anschlüssen an den Arduino:
*   GRD  -> GRD
*   VCC  -> 3.3V
*   SCL  -> A5
*   SDA  -> A4
*   
*   
*   
*/
#ifndef BMP_SENSOR_LIB_H
#define BMP_SENSOR_LIB_H

// Imports von Arduino-Libaries
#include <Arduino.h>
#include <Wire.h>

class BMPSensorHandler{

    private:
        // * * Objektvariablen * * //

        #define BMP085_ADDRESS 0x77

        const unsigned char OSS = 0;  // Oversampling Setting

        // Calibration values
        int ac1;
        int ac2;
        int ac3;
        unsigned int ac4;
        unsigned int ac5;
        unsigned int ac6;
        int b1;
        int b2;
        int mb;
        int mc;
        int md;

        // b5 is calculated in bmp085GetTemperature(...), this variable is also used in bmp085GetPressure(...)
        // so ...Temperature(...) must be called before ...Pressure(...).
        long b5; 



        // * * private Hilfsmethoden * * //

        // startUp Methode : immer im Set-Up ausführen
        void bmp085Calibration();

        // Hilfsmethoden zum Berechnen der Werte
        int bmp085ReadInt(unsigned char);
        unsigned int bmp085ReadUT();
        float bmp085GetTemperature(unsigned int);
        unsigned long bmp085ReadUP();
        char bmp085Read(unsigned char);
        long bmp085GetPressure(unsigned long);

    public:
        // * * Konstruktor und Destruktor * * //

        // Konstruktor
        BMPSensorHandler();

        // Destruktor
        ~BMPSensorHandler();

        // * * Instanzmethoden * * //
        // Gibt die Temperatur in °C zurück
        float getTemperature();
        // Gibt den Luftdruck in Pa zurück
        float getPressure();

};




#endif