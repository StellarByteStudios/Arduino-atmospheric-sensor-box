/*
*   Libary um ein MikroSD-Karten für Arduino zu
*   benutzen und zu verwalten
*   
*   Die Libary ist geschrieben für den 
*   AZ-Delivery SPI Reader Micro
*   Dieser Unterstützt SD-Karten formatiert mit
*   FAT16/FAT32 bis 32 GB
*   
*   Die Libary soll mit c++ Objectorientiert arbeiten,
*   sodass das ganze Handling von Abspeicherungen in
*   ein entsprechendes Objekt abstrahiert wird
*   
*   Anschlüssen an den Arduino:
*   GRD  -> GRD
*   VCC  -> 5V
*   MOSI -> D11
*   MISO -> D12
*   SCK  -> D13
*   CS   -> Platformabhängig
*           -> Arduino Uno:  D10
*           -> Arduino Mega: D53
*   
*   
*   
*/
#ifndef SD_HANDLING_LIB_H;
#define SD_HANDLING_LIB_H;

// Imports von Arduino-Libaries
#include <SPI.h>
#include <SD.h>


class SdHandler{

    private:
        // * * Objektvariablen * * //

        // DataPort abhängig von Mikrocontroller
        // Arduio Standart CS = 10
        int dataPortCS;
        // Serieller Port der Konsole
        int serialPort;
        // Name der Datei in der die Daten gespeichert werden
        String filePath;

        // * * private Hilfsmethoden * * //

        // Hilfsmethode, die String auf Karte speichert
        // Bei Fehler return true, sonst return false
        bool printToCard(String);

        // Initialisieren der Karte beim Set-Up
        // return true bei Fehler
        bool initialize();


    public:
        // * * Konstruktor und Destruktor * * //

        // Konstruktor (CS-port, serial port, file name)
        SdHandler(int, int, String, int);

        // Destruktor
        ~SdHandler();

        // * * Instanzmethoden * * //

        // Schreibt String auf die SD-Karte und gibt
        // Auskunft darüber über die Serielle Konsole
        // Bei Fehler return true, sonst return false
        bool println(String);



        // * * Debugging * * //
        
        // Gibt alle Instanzvariablen auf der Konsole aus
        void dumpObjectDataToSerial();

        // Gib die Daten der SD-Karte aus
        // Return true bei Fehler
        // Läuft nicht immer richtig durch Sollte man also nicht so oft verwenden
        // Geht bisher immer kaputt, wenn man sie mehrmals verwendet
        bool dumpCardDataToSerial();

};




#endif