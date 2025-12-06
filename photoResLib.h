/*
*   Libary um die Helligkeit mit einem Photowiderstand zu
*   Messen.
* 
*   Die Libary soll vereinfachen und wird mit einem 
*   Spannungsteiler betrieben. Dabei werden GRD an einen
*   Ohmschen Widerstand (Empfehlung: 1 kΩ) und VCC an den
*   Fotowiderstand angeschlossen. Genau dazwischen wird 
*   der DataPin angeschlossen.
*   Es wird also die Spannung am Ohmschen Widerstand 
*   gemessen.
*
*   Hat der Widerstand diesen Wert, dann wird bei sehr
*   intensiver Einstrahlung der rawValue etwa bei 980 
*   liegen (getestet mit Taschenlampe[3000 lm])
*
*   Begründung der Wahl:
*   Der Fotowiderstand hat einen geringeren Widerstand
*   bei größerer Lichteinstrahlung, d.h. bei höherer
*   Einstrahlung fällt weniger Spannung am Fotowiderstand
*   ab. Deswegen Messen am ohmschen Widerstand da so
*   ein höherer gemessener Wert eine höhere Lichteinstrahlung
*   Bedeutet
*
*/
#ifndef PHOTO_RES_LIB_H;
#define PHOTO_RES_LIB_H;

#include <Arduino.h>

class PhotoRes{

    private:
        // * * Objektvariablen * * //

        // Analoger DataPort abhängig vom Aufbau
        int dataPort;      

    public:
        // * * Konstruktor und Destruktor * * //

        // Konstruktor (DataPort)
        // Default Port = A0
        PhotoRes();
        PhotoRes(int);

        // Destruktor
        ~PhotoRes();

        
        // * * Instanzmethoden * * //

        // Gibt die Rohen Daten zurück 
        // ~ von 0 bis 1024
        int getLightValue();

        // Gibt Daten als Spannung am Ohmschen Widerstand zurück
        // ~ von 0 bis 5V
        float getLightVoltage();


        // Gibt die Daten als Prozent der Rohdaten zurück
        // ~ von 0 bis 100%
        float getLightPercentage();


};

#endif;