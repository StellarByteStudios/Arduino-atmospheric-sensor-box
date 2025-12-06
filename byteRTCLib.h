/*
*   Libary um ein RTC-Modul für Arduino zu
*   benutzen und zu verwalten
*   
*   Die Libary ist geschrieben für das
*   DS3231 RTC-Modul
*   
*   Die Libary soll mit c++ Objectorientiert arbeiten,
*   ist jedoch sehr abgespeckt, da nicht viel Funktionalität
*   darin implementiert wurde.
*   
*   Anschlüssen an den Arduino:
*   GRD  -> GRD
*   VCC  -> 5V
*   SCK -> A4
*   SCL -> A5
*   
*/



#ifndef BYTE_RTC_LIB_H;
#define BYTE_RTC_LIB_H;

// Imports
#include <RTClib.h>


class RTCClockHandler{

    private:
        // * * Objektvariablen * * //

        // Objekt das bereits aus der Libary kommt
        RTC_DS1307 clockObject;

    public:
        // * * Konstruktor und Destruktor * * //

        // Konstruktor (syncOnStartup, SerialPort)
        RTCClockHandler(bool, int);

        // Destruktor
        ~RTCClockHandler();

        // * * Instanzmethoden * * //

        // Schreibt String auf die SD-Karte und gibt
        String getTime();



};




#endif