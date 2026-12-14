#include "ObjetoTrampaFlechas.h"
using namespace sf;
using namespace std;

ObjetoTrampaFlechas::ObjetoTrampaFlechas(int direccion): ObjetoTrampa("Imagenes/TrampaFlecha.png", Vector2f(0, 0)), m_direccion(direccion) {
	if (m_direccion == 1) {
		m_sprite.setOrigin(0.f, 0.f);
	} else {
		m_sprite.setOrigin(60.f, 0.f);
	}
	m_sprite.setScale(m_direccion, 1.f);
}

int ObjetoTrampaFlechas::Direccion(){
	return m_direccion;
};

bool ObjetoTrampaFlechas::EsSolido(){
	return true;
}
bool ObjetoTrampaFlechas::EsTrampaFlechas(){
	return true;
}

void ObjetoTrampaFlechas::Actualizar(float dt){
	if(m_tiempo_restante >= 0.f){
		m_tiempo_restante -=dt;
	}
}
bool ObjetoTrampaFlechas::PuedeDisparar(){
	return m_tiempo_restante <= 0.f; 
}

void ObjetoTrampaFlechas::Disparar(){ 
	m_tiempo_restante = m_cooldown; 
}

