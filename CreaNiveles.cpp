#include "CreaNiveles.h"
#include "ObjetoMuroSolido.h"
#include "ObjetoMuroFragil.h"
#include "ObjetoMuroVacio.h"
#include "ObjetoMuro.h"
#include "ObjetoEscalera.h"
#include "ObjetoTrampaPinche.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include "ObjetoMoneda.h"
#include <cmath>
#include "ObjetoPuerta.h"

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
	case '#': return new ObjetoMuroSolido;
	case 'F': return new ObjetoMuroFragil;
	case '.': return new ObjetoMuroVacio;
	case 'E': return new ObjetoEscalera;
	case '^': return new ObjetoTrampaPinche('^');
	case 'v': return new ObjetoTrampaPinche('v');
	case '<': return new ObjetoTrampaPinche('<');
	case '>': return new ObjetoTrampaPinche('>');
	case 'M': return new ObjetoMoneda;
	case 'P': return new ObjetoPuerta;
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

matrix<Objeto*> CreaNiveles::ObtenerMapa() const {
	return elementos;
}

Objeto* CreaNiveles::ObtenerObjeto(int i, int j){
	return elementos[i][j];
}
void CreaNiveles::VaciarCelda(int i, int j){
	delete elementos[i][j];
	ColocarObjeto(i, j, new ObjetoMuroVacio); //ColocarObjeto lo posiciona y lo guarda en la matriz
}
