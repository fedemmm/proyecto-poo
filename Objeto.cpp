#include "Objeto.h"
#include <iostream>
using namespace sf;
using namespace std;

Objeto::Objeto(string ruta, Vector2f pos) {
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

Objeto::~Objeto() {}

Objeto::Objeto(const Objeto& otro) {
	t = otro.t;
	s = otro.s;
	m_pos = otro.m_pos;
	s.setTexture(t);  // el sprite debe apuntar a NUESTRA textura, no a la de otro
}

Objeto& Objeto::operator=(const Objeto& otro) {
	t = otro.t;
	s = otro.s;	         
	m_lado = otro.m_lado;
	m_pos = otro.m_pos;
	s.setTexture(t);    // reapuntar el sprite a nuestra textura
	return *this;
}

void Objeto::Actualizar() {
	
}

void Objeto::Dibujar(RenderWindow &w) {
	w.draw(s);
}

void Objeto::ModifPos(Vector2f pos) {
	m_pos = pos;
	s.setPosition(m_pos.x,m_pos.y);
}

float Objeto::LongLado() {
	return m_lado;
}
