#include "Muro.h"
#include <iostream>
using namespace sf;
using namespace std;

Muro::Muro(string ruta, Vector2f pos) {
	if (!t.loadFromFile(ruta)) {
		cout<<"No se pudo cargar la imagen "<<ruta<<endl;
	}
	m_lado = 60.f;
	m_pos = pos;
	s.setTexture(t);
	s.setPosition(m_pos.x, m_pos.y);
	float escala = 60.f/t.getSize().x;
	s.setScale(escala, escala);
}

Muro::~Muro() {}

Muro::Muro(const Muro& otro) {
	t = otro.t;
	s = otro.s;
	m_pos = otro.m_pos;
	s.setTexture(t);  // el sprite debe apuntar a NUESTRA textura, no a la de otro
}

Muro& Muro::operator=(const Muro& otro) {
	t = otro.t;
	s = otro.s;	         
	m_lado = otro.m_lado;
	m_pos = otro.m_pos;
	s.setTexture(t);    // reapuntar el sprite a nuestra textura
	return *this;
}
void Muro::Actualizar() {
	
}

void Muro::Dibujar(RenderWindow &w) {
	w.draw(s);
}

float Muro::LongLado() {
	return m_lado;
}

void Muro::ModifPos(Vector2f pos) {
	m_pos = pos;
	s.setPosition(m_pos.x,m_pos.y);
}
