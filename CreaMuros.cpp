#include "CreaMuros.h"
#include "MuroSolido.h"
using namespace sf;
using namespace std;

CreaMuros::CreaMuros() {
	for (int i=0; i<30; i++) {
		MuroSolido *m = new MuroSolido;
		m->ModifPos(i * m->LongLado(), 0);
		muritos.push_back(m);
	}
}

CreaMuros::~CreaMuros() {
	for (int i=0; i<muritos.size(); i++) {
		delete muritos[i];
	}
}

void CreaMuros::Actualizar() {
	for (int i=0; i<muritos.size(); i++) {
		muritos[i]->Actualizar();
	}
}

void CreaMuros::Dibujar(RenderWindow &w) {
	for (int i=0; i<muritos.size(); i++) {
		muritos[i]->Dibujar(w);
	}
}
