# Arduino atmospheric sensor-box
A little Arduino project for taking messurements of different air-properties and saving them in CSV for later analysis


Most of the Parts exist as Modules also written by me:

* SD-card writer: https://github.com/StellarByteStudios/SD-CardLogger-Arduino-Libary
* RTC module: https://github.com/StellarByteStudios/DS3231-RTC-Arduino-Libary
* Temp/Humid sensor DHT11: https://github.com/StellarByteStudios/DHT11-Arduino-Libary
* Air pressure module: https://github.com/StellarByteStudios/BMP180-Arduino-Libary
* Photo sensor: No own lib


Warning: I had struggle with the RAM usage on the Arduino Uno 3. Somtimes data was corrupted, because of overflows