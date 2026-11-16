#include "CreaMuros.h"
#include "MuroSolido.h"
#include "MuroFragil.h"
#include "MuroVacio.h"
using namespace sf;
using namespace std;

CreaMuros::CreaMuros() : muritos(32,18) {
	for (int i=0; i<32; i++) {
		for (int j=0; j<18; j++) {
			Muro *m = new MuroVacio;
			muritos[i][j] = m;
		}
	}
	for (int i=0; i<32; i++) {
		Muro *m = new MuroSolido;
		Vector2f pos = {i * m->LongLado(), 0};
		m->ModifPos(pos);
		muritos[i][0] = m;
	}
	for (int i=1; i<18; i++) {
		Muro *m = new MuroSolido;
		Vector2f pos = {0, i * m->LongLado()};
		m->ModifPos(pos);
		muritos[0][i] = m;
	}
	for (int i=1; i<18; i++) {
		Muro *m = new MuroSolido;
		Vector2f pos = {1920-m->LongLado(), i * m->LongLado()};
		m->ModifPos(pos);
		muritos[31][i] = m;
	}
	for (int i=1; i<31; i++) {
		Muro *m = new MuroSolido;
		Vector2f pos = {i * m->LongLado(), 1080-m->LongLado()};
		m->ModifPos(pos);
		muritos[i][17] = m;
	}
	Muro *m = new MuroFragil;
	Vector2f pos = {120,120};
	m->ModifPos(pos);
	muritos[1][1] = m;
}

CreaMuros::~CreaMuros() {
	for (int i=0; i<muritos.size(0); i++) {
		for (int j=0; j<muritos.size(1); j++) {
			delete muritos[i][j];
		}
	}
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
