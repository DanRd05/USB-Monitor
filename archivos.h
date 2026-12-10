#ifndef archivos_H
#define archivos_H

#include <vector>
#include <string>
#include <cstddef>
#include "dispositivos.h"

const int caracteresMaximos = 32;

struct USB_Registrados {
	int id;
	char nombreUSB[caracteresMaximos];
	char tipoUSB[caracteresMaximos];
	char fabricanteUSB[caracteresMaximos];
	char modeloUSB[caracteresMaximos];
	char diaDeRegistro[caracteresMaximos];
	char estadoDelUSB[caracteresMaximos];
	int conexiones;
};

USB_Registrados Programa_a_Archivo(const USB& usb); //Convierte los string obtenidos por el manejador de eventos a char para guardarlos en un .bin
USB Archivo_a_Programa(const USB_Registrados& reg);		//Hace lo contrario para que al iniciar el programa pueda leer el archivo bin

bool cargarArchivoBinario(const std::string& rutaArchivo, std::vector<USB>& registros);		  //Lee y carga el bin en el programa
bool guardarArchivoBinario(const std::string& rutaArchivo, const std::vector<USB>& registros);//Escribe el bin usando los char generados anteriormente

bool actualizarRegistroPorIDBinario(const std::string& rutaArchivo, int idBuscado, const USB& usbActualizado);//Acceso aleatorio que busca el ID que el programa le asigna al usb

#endif