#include "Objeto.h"
#include <iostream>
using namespace sf;
using namespace std;

Objeto::Objeto(string ruta, Vector2f posicion) {
	if (!m_textura.loadFromFile(ruta)) {
		cout<<"No se pudo cargar la imagen "<<ruta<<endl;
	}
	m_lado = 60.f;
	m_posicion = posicion;
	m_sprite.setTexture(m_textura);
	m_sprite.setPosition(m_posicion.x, m_posicion.y);
	float escala = 60.f/m_textura.getSize().x;
	m_sprite.setScale(escala, escala);
}

Objeto::~Objeto() {}

Objeto::Objeto(const Objeto& otro) {
	m_textura = otro.m_textura;
	m_sprite = otro.m_sprite;
	m_posicion = otro.m_posicion;
	m_posicion = otro.m_posicion;
	m_sprite.setTexture(m_textura);  // el sprite debe apuntar a NUESTRA textura, no a la de otro
}

Objeto& Objeto::operator=(const Objeto& otro) {
	m_textura = otro.m_textura;
	m_sprite = otro.m_sprite;	         
	m_lado = otro.m_lado;
	m_posicion = otro.m_posicion;
	m_sprite.setTexture(m_textura);    // reapuntar el sprite a nuestra textura
	return *this;
}

bool Objeto::EsSolido() {
	return false;
}

void Objeto::Actualizar(float dt) {
	
}

void Objeto::Dibujar(RenderWindow &w) {
	w.draw(m_sprite);
}

void Objeto::ModificarPosicion(Vector2f posicion) {
	m_posicion = posicion;
	m_sprite.setPosition(m_posicion.x,m_posicion.y);
}

float Objeto::LongLado() {
	return m_lado;
}

bool Objeto::EsEscalera(){
	return false;
}
bool Objeto::EsPinche(){
	return false;
}
bool Objeto::EsPuerta(){
	return false;
}
bool Objeto::EsFragil(){
	return false;
}
bool Objeto::EsMoneda(){
	return false;
}
bool Objeto::RecibirGolpe(){
	return false;
}
bool Objeto::EsTrampaFlechas(){
	return false; 
}
void Objeto::CambiarTextura(string ruta){
	m_textura.loadFromFile(ruta);
	m_sprite.setTexture(m_textura);
	return;
}
