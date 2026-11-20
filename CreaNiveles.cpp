#include "CreaNiveles.h"
#include "MuroSolido.h"
#include "MuroFragil.h"
#include "MuroVacio.h"
#include "Muro.h"
#include "Escalera.h"
#include "Pinche.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include "Moneda.h"
#include <cmath>

using namespace sf;
using namespace std;

CreaNiveles::CreaNiveles() : elementos(32,18) {}

CreaNiveles::~CreaNiveles() {
	for (int i=0; i<elementos.size(0); i++) {
		for (int j=0; j<elementos.size(1); j++) {
			delete elementos[i][j];
		}
	}
}

Objeto* CreaNiveles::CrearObjeto(char c) {
	switch (c) {
	case '#': return new MuroSolido;
	case 'F': return new MuroFragil;
	case '.': return new MuroVacio;
	case 'E': return new Escalera;
	case '^': return new Pinche('^');
	case 'v': return new Pinche('v');
	case '<': return new Pinche('<');
	case '>': return new Pinche('>');
	case 'M': return new Moneda;
	}
}

void CreaNiveles::ColocarObjeto(int i, int j, Objeto* m) {
	float lado = m->LongLado();
	Vector2f posicion = {i * lado, j * lado};
	m->ModificarPosicion(posicion);
	elementos[i][j] = m;
}

void CreaNiveles::CargarNivel(int num) {
	stringstream ruta;
	ruta<<"Niveles/Nivel"<<num<<".txt";
	ifstream archin(ruta.str());
	if (!archin.is_open()) {
		throw runtime_error("No se pudo abrir el archivo: "+ruta.str());
	}

	vector<string> filas;
	string linea;
	while (getline(archin, linea)) {
		filas.push_back(linea);
	}

	for (int j=0; j<18; j++) {
		for (int i=0; i<32; i++) {
			ColocarObjeto(i, j, CrearObjeto(filas[j][i]));
		}
	}	
	
	archin.close();
}

void CreaNiveles::Actualizar() {
	for (int i=0; i<elementos.size(0); i++) {
		for (int j=0; j<elementos.size(1); j++) {
			elementos[i][j]->Actualizar();
		}
	}
}

void CreaNiveles::Dibujar(RenderWindow &w) {
	for (int i=0; i<elementos.size(0); i++) {
		for (int j=0; j<elementos.size(1); j++) {
			elementos[i][j]->Dibujar(w);
		}
	}
}


bool CreaNiveles::Colisiona(const FloatRect &rectangulo) {
	int i0 = rectangulo.left / tamanio;
	int j0 = rectangulo.top / tamanio;
	int i1 = (rectangulo.left + rectangulo.width) / tamanio;
	int j1 = (rectangulo.top + rectangulo.height) / tamanio;
	
	int ancho = elementos.size(0);
	int alto  = elementos.size(1);
	
	for (int i = i0; i <= i1; i++) {
		for (int j = j0; j <= j1; j++) {
			FloatRect celda(i * tamanio, j * tamanio, tamanio, tamanio);
			if (!rectangulo.intersects(celda))
				continue;
			
			if (i < 0 or i >= ancho or j < 0 or j >= alto)
				return true;          // fuera del mapa: se trata como pared
			
			Objeto *objeto = elementos[i][j];
			if (objeto == nullptr)
				return true;          // celda sin cargar: nivel incompleto
			
			if (objeto->EsSolido())
				return true;
		}
	}
	return false;
}
