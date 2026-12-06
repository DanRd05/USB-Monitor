#ifndef dispositivos_H
#define dispositivos_H

//Declaramos todas las clases que necesitaremos en dispositivos.cpp
 
 void detectarUSB();
 
 int reconocerUSB(std::string USBs[]);
 
 bool USBexiste(std::string unidad, std::string dispositivos[], int cantidad);
 
#endif