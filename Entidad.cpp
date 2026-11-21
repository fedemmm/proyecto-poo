#include "Entidad.h"
#include "CreaNiveles.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <cmath>
#include "matrix"
#include "Objeto.h"
using namespace std;
using namespace sf;

Entidad::Entidad(float x, float y, Hitbox hitbox, const CreaNiveles &crea_nivel) : m_hitbox(hitbox), m_posicion(x, y), m_crea_nivel(crea_nivel) {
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

FloatRect Entidad::Rectangulo() const {
	return m_hitbox.Rectangulo(m_posicion);
}


bool Entidad::EnSuelo() const {
	return Colisiona(m_hitbox.FranjaDeApoyo(m_posicion));
}

bool Entidad::MoverEje(float dx, float dy){
	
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
	
	if(Colisiona(m_hitbox.RectanguloDesplazado(m_posicion,Vector2f(s,0.f)))){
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
		
		if(Colisiona(m_hitbox.RectanguloDesplazado(m_posicion,Vector2f(0.f,s)))){
			m_velocidad.y=0;
			choque=true;
			break;
		}
		m_posicion.y+=s;
		restante-=s;
		
	}
	return choque;
}

bool Entidad::Colisiona(const FloatRect &rectangulo) const {
	const matrix<Objeto*> &mapa = m_crea_nivel.ObtenerMapa();
	int ancho = mapa.size(0);
	int alto = mapa.size(1);
	
	int i0 = rectangulo.left / tamanio;
	int j0 = rectangulo.top / tamanio;
	int i1 = (rectangulo.left + rectangulo.width) / tamanio;
	int j1 = (rectangulo.top + rectangulo.height) / tamanio;
	
	for (int i = i0; i <= i1; i++) {
		for (int j = j0; j <= j1; j++) {
			FloatRect celda(i * tamanio, j * tamanio, tamanio, tamanio);
			if (!rectangulo.intersects(celda))
				continue;
			
			if (i < 0 or i >= ancho or j < 0 or j >= alto)
				return true;          // fuera del mapa: se trata como pared
			
			Objeto *objeto = mapa[i][j];
			if (objeto == nullptr)
				return true;          // celda sin cargar: nivel incompleto
			
			if (objeto->EsSolido())
				return true;
		}
	}
	return false;
}
