#include "Muro.h"
#include <iostream>
using namespace sf;
using namespace std;

Muro::Muro(string ruta, float escala, int posx, int posy) {
	t.loadFromFile(ruta);
	m_lado = t.getSize().x * escala;
	m_posx = posx;
	m_posy = posy;
	s.setTexture(t);
	s.setPosition(m_posx, m_posy);
	s.setScale(escala, escala);
}

Muro::~Muro() {}

void Muro::Actualizar() {
	
}

void Muro::Dibujar(RenderWindow &w) {
	w.draw(s);
}

int Muro::LongLado() {
	return m_lado;
}

void Muro::ModifPos(int x, int y) {
	m_posx = x;
	m_posy = y;
	s.setPosition(x,y);
}
