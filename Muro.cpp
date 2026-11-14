#include "Muro.h"
using namespace sf;
using namespace std;

Muro::Muro(string ruta, int posx, int posy) {
	t.loadFromFile(ruta);
	m_lado = t.getSize().x * 0.25;
	m_posx = posx;
	m_posy = posy;
	s.setTexture(t);
	s.setPosition(m_posx, m_posy);
	s.setScale(0.25, 0.25);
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
