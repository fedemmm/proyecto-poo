#include "Entidad.h"
#include "CreaNiveles.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <cmath>
using namespace std;
using namespace sf;

Entidad::Entidad(float x, float y, Hitbox hitbox) : m_hitbox(hitbox), m_posicion(x, y) {
	m_sprite.setPosition(m_hitbox.PosicionSprite(m_posicion));
}


void Entidad::Dibujar(RenderWindow &ventana){
	m_sprite.setPosition(m_hitbox.PosicionSprite(m_posicion)) ;//sincronizacion del sprite y la hitbox
	ventana.draw(m_sprite);
}

Vector2f Entidad::ObtenerVelocidad(){
	return m_velocidad;
}

Vector2f Entidad::ObtenerPosicion(){
	return m_posicion;
}



bool Entidad::EnSuelo(CreaNiveles &crea_niveles) const {
	return crea_niveles.Colisiona(m_hitbox.FranjaDeApoyo(m_posicion));
}

bool Entidad::MoverEje(float dx, float dy, CreaNiveles &crea_niveles){
	
	bool choque=false;
	
	//eje x primero por prioridad de colisionr
	float restante=dx;
	
	float s;
	while(restante!=0){
	if (fabs(restante) < 1.f) {
		s = restante;        // si lo que falta es menos de 1 px, dar todo lo que falta
	} else if (restante > 0) {
		s = 1.f;            // falta mucho y es hacia la derecha/abajo: avanzar +1 px
	} else {
		s = -1.f;           // falta mucho y es hacia la izquierda/arriba: avanzar -1 px
	}
	//todo esto para avanzar de a poco y no saltear paredes si va muy rapido
	
	if(crea_niveles.Colisiona(m_hitbox.RectanguloDesplazado(m_posicion,Vector2f(s,0.f)))){
		m_velocidad.x=0.f;
		choque=true;//devuelve true si choco con un muro solido
		break;
	}
	m_posicion.x+=s;
	restante-=s;
	}
	
	//lo mismo pero para el eje y ahora
	
	restante=dy;
	while(restante!=0){
		
		if (fabs(restante) < 1.f) {
			s = restante;        // si lo que falta es menos de 1 px, dar todo lo que falta
		} else if (restante > 0) {
			s = 1.f;            // falta mucho y es hacia la derecha/abajo: avanzar +1 px
		} else {
			s = -1.f;           // falta mucho y es hacia la izquierda/arriba: avanzar -1 px
		}
		
		if(crea_niveles.Colisiona(m_hitbox.RectanguloDesplazado(m_posicion,Vector2f(0.f,s)))){
			m_velocidad.y=0;
			choque=true;
			break;
		}
		m_posicion.y+=s;
		restante-=s;
		
	}
	return choque;
}


FloatRect Entidad::Rectangulo() const {
	return m_hitbox.Rectangulo(m_posicion);
}
