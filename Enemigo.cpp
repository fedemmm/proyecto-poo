#include "Enemigo.h"
#include <iostream>
using namespace std;
using namespace sf;


Enemigo::Enemigo(float x,float y,const CreaNiveles &crea_nivel):Entidad(x,y,Hitbox(40.f, 55.f, Vector2f(-8.f, -2.f)), crea_nivel){
	
	m_muerto.loadFromFile("Imagenes/Enemigo/EnemigoMuerto.png");
	m_sprite.setTexture(m_muerto);
	
}


int Enemigo::VerDireccion(){
	return m_direccion;
}

void Enemigo::Actualizar(float dt){
	m_velocidad.x=75.f;
	const float gravedad = 1400.f;
	const float velocidad_caida_maxima = 6000.f;
	
	if(!EnSuelo()){
		m_velocidad.y+= gravedad*dt;
		if (m_velocidad.y > velocidad_caida_maxima)		//gravedad
			m_velocidad.y = velocidad_caida_maxima;
		
	}
	
	if(TocaObjeto(m_hitbox.RectanguloDesplazado(m_posicion,Vector2f(m_direccion*5.f,0.f)),[](Objeto *o){ return o->EsSolido();})){
		EspejarSprite(m_direccion);
		m_direccion= -m_direccion;
	}
	if(!TocaObjeto(m_hitbox.RectanguloDesplazado(m_posicion,Vector2f(m_direccion*40.f,1.f)),[](Objeto *o){ return o->EsSolido();})){
		EspejarSprite(m_direccion);
		m_direccion= -m_direccion;
	}
	
	
	MoverEje(m_direccion * m_velocidad.x * dt,0.f);//velocidad fija segun la direccion del enemigo
	MoverEje(0.f, m_velocidad.y * dt);
}

void Enemigo::Morir(){
	m_vivo=false;
}
bool Enemigo::EstaVivo(){
	return m_vivo;
}
