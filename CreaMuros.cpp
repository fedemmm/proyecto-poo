#include "CreaMuros.h"
#include "MuroSolido.h"
#include "MuroFragil.h"
#include "MuroVacio.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
using namespace sf;
using namespace std;

CreaMuros::CreaMuros() : muritos(32,18) {}

CreaMuros::~CreaMuros() {
	for (int i=0; i<muritos.size(0); i++) {
		for (int j=0; j<muritos.size(1); j++) {
			delete muritos[i][j];
		}
	}
}

Muro* CreaMuros::CrearMuro(char c) {
	switch (c) {
	case '#': return new MuroSolido;
	case 'F': return new MuroFragil;
	case '.': return new MuroVacio;
	}
}

void CreaMuros::ColocarMuro(int i, int j, Muro* m) {
	float lado = m->LongLado();
	Vector2f pos = {i * lado, j * lado};
	m->ModifPos(pos);
	muritos[i][j] = m;
}

void CreaMuros::CargarNivel(int num) {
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
			ColocarMuro(i, j, CrearMuro(filas[j][i]));
		}
	}	
	
	archin.close();
}

void CreaMuros::Actualizar() {
	for (int i=0; i<muritos.size(0); i++) {
		for (int j=0; j<muritos.size(1); j++) {
			muritos[i][j]->Actualizar();
		}
	}
}

void CreaMuros::Dibujar(RenderWindow &w) {
	for (int i=0; i<muritos.size(0); i++) {
		for (int j=0; j<muritos.size(1); j++) {
			muritos[i][j]->Dibujar(w);
		}
	}
}
