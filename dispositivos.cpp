#ifndef dispositivos_H
#define dispositivos_H

#include <iostream>
// las siguientes son las bibliotecas de Windows que nos permitirán consultar la información sobre los dispositivos e interfaces
#include <windows.h>
#include <setupapi.h>
#include <usbiodef.h>
#include <initguid.h>

#include "dispositivos.h" 

//definimos el identificador GUID que representa la interfaz de los dispositivos USB
DEFINE_GUID( 
    GUID_DEVINTERFACE_USB_DEVICE,
    0xA5DCBF10,
    0x6530,
    0x11D2,
    0x90, 0x1F,
    0x00, 0xC0, 0x4F, 0xB9, 0x51, 0xED
);

void detectarUSB() {
	//obtenemos un conjunto de información sobre las interfaces USB que coinciden con nuestro GUID
    HDEVINFO dispUSB = SetupDiGetClassDevs(
        &GUID_DEVINTERFACE_USB_DEVICE, 			// Tipo de interfaz que buscamos, en este caso las unidades USB
        NULL, 									// Nombre del dispositivo, el cual no se filtra (por el momento)
        NULL,									// La ventana, tampoco la especificamos (por el momento)
        DIGCF_PRESENT | DIGCF_DEVICEINTERFACE	// Buscamos interfaces presentes y de dispositivo
    );
	
	//aquí comprobamos si Windows pudo encontrar los dispositivos correctamente
    if (dispUSB == INVALID_HANDLE_VALUE) {
        std::cout << "Error al buscar dispositivos.\n";
        return;
    }
	
	//aquí declaramos el array donde guardaremos la información de cada interfaz USB recuperada en la búsqueda
    SP_DEVICE_INTERFACE_DATA interUSB;
    interUSB.cbSize = sizeof(SP_DEVICE_INTERFACE_DATA); // Tamaño de la estructura

    int conti = 0; // Contador del numero de interfaces

    //recorremos las interfaces USB encontradas y registradas, SetupDiEnumDeviceInterfaces busca una interfaz según el índice que le proporcionamos
    while (SetupDiEnumDeviceInterfaces(
        dispUSB,							// Conjunto de dispositivos registrados
        NULL,								// No apunta a un dispositivo especifico (por el momento)
        &GUID_DEVINTERFACE_USB_DEVICE,		// Tipo de interfaz que buscamos
        conti,								// Indice basado en nuestro contador
        &interUSB							// Aquí se guardamos la información encontrada
    )) {
        conti++;
    }

	//mostrar el resultado de la búsqueda 
    if (conti > 0) {
        std::cout << "Se encontraron "
                  << conti
                  << " dispositivos USB.\n";
    }
    else {
        std::cout << "No se encontraron dispositivos USB.\n";
    }

    SetupDiDestroyDeviceInfoList(dispUSB); //liberamos la información que Windows reservó durante la búsqueda de dispositivos.
}

#endif