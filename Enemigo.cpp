#include "Enemigo.h"

using namespace std;
using namespace sf;


Enemigo::Enemigo(float x,float y,const CreaNiveles &crea_nivel):Entidad(x,y,Hitbox(40.f, 55.f, Vector2f(-8.f, -2.f)), crea_nivel){
	
	m_muerto.loadFromFile("Imagenes/EnemigoMuerto.png");
	m_sprite.setTexture(m_muerto);
}


int Enemigo::VerDireccion(){
	return m_direccion;
}

void Enemigo::Actualizar(float dt){
	//completar con movimiento automatico de los enemigos
}

void Enemigo::Morir(){
	m_vivo=false;
}
bool Enemigo::EstaVivo(){
	return m_vivo;
}
