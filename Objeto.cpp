#include "Objeto.h"
#include <iostream>
using namespace sf;
using namespace std;

const float TAM = 60.f;//sirve para el metodo colisiona de creaniveles, es el tamaño de cada celda

Objeto::Objeto(string ruta, Vector2f pos) {
	if (!m_textura.loadFromFile(ruta)) {
		cout<<"No se pudo cargar la imagen "<<ruta<<endl;
	}
	m_lado = 60.f;
	m_pos = pos;
	m_sprite.setTexture(m_textura);
	m_sprite.setPosition(m_pos.x, m_pos.y);
	float escala = 60.f/m_textura.getSize().x;
	m_sprite.setScale(escala, escala);
}

Objeto::~Objeto() {}

Objeto::Objeto(const Objeto& otro) {
	m_textura = otro.m_textura;
	m_sprite = otro.m_sprite;
	m_pos = otro.m_pos;
	m_sprite.setTexture(m_textura);  // el sprite debe apuntar a NUESTRA textura, no a la de otro
}

Objeto& Objeto::operator=(const Objeto& otro) {
	m_textura = otro.m_textura;
	m_sprite = otro.m_sprite;	         
	m_lado = otro.m_lado;
	m_pos = otro.m_pos;
	m_sprite.setTexture(m_textura);    // reapuntar el sprite a nuestra textura
	return *this;
}

bool Objeto::EsSolido() {
	return false;
}



void Objeto::Actualizar() {
	
}

void Objeto::Dibujar(RenderWindow &w) {
	w.draw(m_sprite);
}

void Objeto::ModifPos(Vector2f pos) {
	m_pos = pos;
	m_sprite.setPosition(m_pos.x,m_pos.y);
}

float Objeto::LongLado() {
	return m_lado;
}
