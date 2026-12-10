#include <fstream>
#include <cstring>
#include "archivos.h"

namespace {
	template <size_t N>
	void pasarStringAChar(char (&destino)[N], const std::string& origen){//usa strncpy para pasar los string a char
		std::strncpy(destino, origen.c_str(), N-1);
		destino[N-1] = '\0';
	}
}

USB_Registrados Programa_a_Archivo(const USB& usb) {
	USB_Registrados reg;
	std::memset(&reg, 0, sizeof(USB_Registrados));

	reg.id = usb.id;
	pasarStringAChar(reg.nombreUSB, usb.nombreUSB);
	pasarStringAChar(reg.tipoUSB, usb.tipoUSB);
	pasarStringAChar(reg.fabricanteUSB, usb.fabricanteUSB);
	pasarStringAChar(reg.modeloUSB, usb.modeloUSB);
	pasarStringAChar(reg.diaDeRegistro, usb.diaDeRegistro);
	pasarStringAChar(reg.estadoDelUSB, usb.estadoDelUSB);
	reg.conexiones = usb.conexiones;

	return reg;
}

USB Archivo_a_Programa(const USB_Registrados& reg) {
	USB usb;
	usb.id = reg.id;
	usb.nombreUSB = reg.nombreUSB;
	usb.tipoUSB = reg.tipoUSB;
	usb.fabricanteUSB = reg.fabricanteUSB;
	usb.modeloUSB = reg.modeloUSB;
	usb.diaDeRegistro = reg.diaDeRegistro;
	usb.estadoDelUSB = reg.estadoDelUSB;
	usb.conexiones = reg.conexiones;
	return usb;
}

bool cargarArchivoBinario(const std::string& rutaArchivo, std::vector<USB>& registros) {
	std::ifstream archivo(rutaArchivo, std::ios::in | std::ios::binary);
	if (!archivo.is_open()) {
		// Evita un error critico en caso de no existir el archivo aun
		return false;
	}

	registros.clear();
	USB_Registrados reg;

	while (archivo.read(reinterpret_cast<char*>(&reg), sizeof(USB_Registrados))) {
		registros.push_back(Archivo_a_Programa(reg));
	}

	return true;
}

bool guardarArchivoBinario(const std::string& rutaArchivo, const std::vector<USB>& registros) {
	std::ofstream archivo(rutaArchivo, std::ios::out | std::ios::binary | std::ios::trunc);
	if (!archivo.is_open()) {
		return false;
	}

	for (size_t i = 0; i < registros.size(); i++) {
		USB_Registrados reg = Programa_a_Archivo(registros[i]);
		archivo.write(reinterpret_cast<const char*>(&reg), sizeof(USB_Registrados));
		if (!archivo.good()) {
			return false;
		}
	}

	return true;
}

bool actualizarRegistroPorIDBinario(const std::string& rutaArchivo, int idBuscado, const USB& usbActualizado) {
	std::fstream archivo(rutaArchivo, std::ios::in | std::ios::out | std::ios::binary);
	if (!archivo.is_open()) {
		return false;
	}

	USB_Registrados actual;
	while (archivo.read(reinterpret_cast<char*>(&actual), sizeof(USB_Registrados))) {
		if (actual.id == idBuscado) {
			std::streamoff tamReg = static_cast<std::streamoff>(sizeof(USB_Registrados));
			archivo.seekp(-tamReg, std::ios::cur);

			USB_Registrados nuevo = Programa_a_Archivo(usbActualizado);
			archivo.write(reinterpret_cast<const char*>(&nuevo), tamReg);
			return archivo.good();
		}
	}

	return false;
}