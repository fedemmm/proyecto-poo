#include "CreaMuros.h"
using namespace sf;
using namespace std;

CreaMuros::CreaMuros() {
	for (int i=0; i<30; i++) {
		Muro m;
		m.ModifPos(i*m.LongLado(),0);
		muritos.push_back(m);
	}
}
void CreaMuros::Actualizar() {
	for (int i=0; i<30; i++) {
		muritos[i].Actualizar();
	}
}
void CreaMuros::Dibujar(RenderWindow &w) {
	for (int i=0; i<30; i++) {
		muritos[i].Dibujar(w);
	}
}
