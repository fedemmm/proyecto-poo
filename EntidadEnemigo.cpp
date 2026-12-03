#include "EntidadEnemigo.h"
#include <iostream>
using namespace std;
using namespace sf;


EntidadEnemigo::EntidadEnemigo(float x,float y,const CreaNiveles &crea_nivel):Entidad(x,y,Hitbox(40.f, 55.f, Vector2f(-8.f, -2.f)), crea_nivel){
	
	m_direccion=1;
	
	m_correr.resize(6);
	m_correr[0].loadFromFile("Imagenes/Enemigo/esqueleto_caminar_01.png");
	m_correr[1].loadFromFile("Imagenes/Enemigo/esqueleto_caminar_02.png");
	m_correr[2].loadFromFile("Imagenes/Enemigo/esqueleto_caminar_03.png");
	m_correr[3].loadFromFile("Imagenes/Enemigo/esqueleto_caminar_04.png");
	m_correr[4].loadFromFile("Imagenes/Enemigo/esqueleto_caminar_05.png");
	m_correr[5].loadFromFile("Imagenes/Enemigo/esqueleto_caminar_06.png");
}


int EntidadEnemigo::VerDireccion(){
	return m_direccion;
}

void EntidadEnemigo::Actualizar(float dt){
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
	
	ActualizarFrameMovimiento(dt,true);
	
	MoverEje(m_direccion * m_velocidad.x * dt,0.f);//velocidad fija segun la direccion del enemigo
	MoverEje(0.f, m_velocidad.y * dt);
}

void EntidadEnemigo::Morir(){
	m_vivo=false;
}
bool EntidadEnemigo::EstaVivo(){
	return m_vivo;
}
