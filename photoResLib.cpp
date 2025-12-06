#ifndef PHOTO_RES_LIB_CPP;
#define PHOTO_RES_LIB_CPP;

#include "photoResLib.h"

PhotoRes::PhotoRes(){
    dataPort = A0;
}

PhotoRes::PhotoRes(int dataPort0){
    dataPort = dataPort0;
}

PhotoRes::~PhotoRes(){
}


int PhotoRes::getLightValue(){
    return analogRead(dataPort);
}

float PhotoRes::getLightVoltage(){
    return this->getLightValue() * (5.0 / 1023.0);
}

float PhotoRes::getLightPercentage(){
    return this->getLightValue() * (100 / 1023.0);
}






#endif;
