#include "Entidad.h"
#include "CreaNiveles.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <cmath>
#include "matrix"
#include "Objeto.h"
#include "ObjetoEscalera.h"
#include "ObjetoMuroSolido.h"
#include <functional>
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
	return TocaObjeto(m_hitbox.FranjaDeApoyo(m_posicion),[](Objeto *o){ return o->EsSolido(); });
}

bool Entidad::MoverEje(float dx, float dy){
	
	
	
	bool choque=false;
	
	//eje x primero por prioridad de colisionr
	float restante=dx;
	float s=dx;
	
	float auxiliar;
	while(restante!=0){
	if (fabs(restante) < 1.f) {
		auxiliar = restante;        // si lo que falta es menos de 1 px, dar todo lo que falta
	} else if (restante > 0) {
		auxiliar = 1.f;            // falta mucho y es hacia la derecha/abajo: avanzar +1 px
	} else {
		auxiliar = -1.f;           // falta mucho y es hacia la izquierda/arriba: avanzar -1 px
	}
	//todo esto para avanzar de a poco y no saltear paredes si va muy rapido
	
	if(TocaObjeto(m_hitbox.RectanguloDesplazado(m_posicion,Vector2f(s,0.f)),[](Objeto *o){ return o->EsSolido(); })){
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
		
		if(TocaObjeto(m_hitbox.RectanguloDesplazado(m_posicion,Vector2f(0.f,s)),[](Objeto *o){ return o->EsSolido(); })){
			m_velocidad.y=0;
			choque=true;
			break;
		}
		m_posicion.y+=s;
		restante-=s;
		
	}
	return choque;
}

bool Entidad::TocaObjeto(const FloatRect &rectangulo,const function <bool(Objeto*)> &condicion) const{
	const matrix<Objeto*> &mapa = m_crea_nivel.ObtenerMapa();
	
	int i0 = floor (rectangulo.left / tamanio);
	int j0 = floor (rectangulo.top / tamanio);
	int i1 = floor ((rectangulo.left + rectangulo.width) / tamanio);
	int j1 = floor ((rectangulo.top + rectangulo.height) / tamanio);
	
	for (int i = i0; i <= i1; i++) {
		for (int j = j0; j <= j1; j++) {
			FloatRect celda(i * tamanio, j * tamanio, tamanio, tamanio);
			if (!rectangulo.intersects(celda))
				continue;
			
			Objeto *objeto = mapa[i][j];
			if (condicion(objeto))
				return true;
		}
	}
	return false;
}


void Entidad::EspejarSprite(int direccion){
	if(direccion==0) return;
	if (direccion == 1) {
		m_sprite.setOrigin(0.f, 0.f);
	} else {
		m_sprite.setOrigin(60.f, 0.f); // ancho de referencia del cuerpo
	}
	m_sprite.setScale(direccion, 1.f);
}


void Entidad::ActualizarFrameMovimiento(float dt,bool corriendo){
	
	if(!corriendo){
		m_tiempo_correr=0;
		m_frame_correr=0;
	}else{
		
		m_tiempo_correr+=dt;
		
		while (m_tiempo_correr >= m_duracion_frame_correr) {
			m_tiempo_correr -= m_duracion_frame_correr;
			m_frame_correr = (m_frame_correr + 1) % m_correr.size();
		}
		//usamos while para que solo avance un cuadro si tiene el tiempo necesario para hacerlo
		m_sprite.setTexture(m_correr[m_frame_correr],true);
		
	}
	
	EspejarSprite(m_direccion);
}

