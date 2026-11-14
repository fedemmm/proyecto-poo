#include "CreaMuros.h"
#include "MuroSolido.h"
#include "MuroFragil.h"
using namespace sf;
using namespace std;

CreaMuros::CreaMuros() {
	for (int i=0; i<32; i++) {
		Muro *m = new MuroSolido(0.2);
		m->ModifPos(i * m->LongLado(), 0);
		muritos.push_back(m);
	}
	for (int i=1; i<18; i++) {
		Muro *m = new MuroSolido(0.2);
		m->ModifPos(0, i * m->LongLado());
		muritos.push_back(m);
	}
	for (int i=1; i<18; i++) {
		Muro *m = new MuroSolido(0.2);
		m->ModifPos(1920-m->LongLado(), i * m->LongLado());
		muritos.push_back(m);
	}
	for (int i=1; i<31; i++) {
		Muro *m = new MuroSolido(0.2);
		m->ModifPos(i * m->LongLado(), 1080-m->LongLado());
		muritos.push_back(m);
	}
	Muro *m = new MuroFragil(0.2);
	m->ModifPos(120, 120);
	muritos.push_back(m);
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
