#include "Muro.h"
using namespace sf;
using namespace std;

Muro::Muro(int posx, int posy) {
	m_posx = posx;
	m_posy = posy;
	t.loadFromFile("Imagenes/Textura muro.png");
	m_lado = t.getSize().x*0.25;
	s.setTexture(t);
	s.setPosition(m_posx,m_posy);
	s.setScale(0.25,0.25);
}

void Muro::Actualizar() {
	//s.move(1,0);
}

void Muro::Dibujar(RenderWindow &w) {
	s.setTexture(t); //se vuelve a definir para que el sprite vuelva a apuntar al texture y no haya problemas al crear el vector muritos (lo dijo gemini).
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
