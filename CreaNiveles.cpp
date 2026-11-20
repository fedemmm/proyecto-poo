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
	Vector2f pos = {i * lado, j * lado};
	m->ModifPos(pos);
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


bool CreaNiveles::Colisiona(const FloatRect &r) {
	int i0 = (int)floor(r.left / TAM);
	int j0 = (int)floor(r.top / TAM);
	int i1 = (int)floor((r.left + r.width) / TAM);
	int j1 = (int)floor((r.top + r.height) / TAM);
	
	int ancho = (int)elementos.size(0);
	int alto  = (int)elementos.size(1);
	
	for (int i = i0; i <= i1; i++) {
		for (int j = j0; j <= j1; j++) {
			FloatRect celda(i * TAM, j * TAM, TAM, TAM);
			if (!r.intersects(celda))
				continue;
			
			if (i < 0 || i >= ancho || j < 0 || j >= alto)
				return true;          // fuera del mapa: se trata como pared
			
			Objeto *o = elementos[i][j];
			if (o == nullptr)
				return true;          // celda sin cargar: nivel incompleto
			
			if (o->EsSolido())
				return true;
		}
	}
	return false;
}
