#ifndef dispositivos_H
#define dispositivos_H

//Declaramos todas las clases que necesitaremos en dispositivos.cpp

struct USB {
	int id;
	std::string nombreUSB;
	std::string tipoUSB;
	std::string fabricanteUSB;
	std::string modeloUSB;
	std::string diaDeRegistro;
	std::string estadoDelUSB;
	int conexiones;
};
 
 void detectarUSB();
 
 int reconocerUSB(std::string USBs[]);
 
 bool USBexiste(std::string unidad, std::string dispositivos[], int cantidad);
 
#endif