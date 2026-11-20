#include "Entidad.h"
#include "CreaNiveles.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <cmath>
using namespace std;
using namespace sf;

Vector2f Entidad::GetPos(){
	return pos;
}
Vector2f Entidad::GetVel(){
	return vel;
}

void Entidad::Dibujar(RenderWindow &w){
	spr.setPosition(hitbox.PosSprite(pos)) ;//sincronizacion del sprite y la hitbox
	w.draw(spr);
}

Entidad::Entidad(float x, float y, Hitbox hb)
	: hitbox(hb), pos(x, y) {
	spr.setPosition(hitbox.PosSprite(pos));
}


bool Entidad::EnSuelo(CreaNiveles &nivel) const {
	return nivel.Colisiona(hitbox.FranjaApoyo(pos));
}



bool Entidad::MoverEje(float dx, float dy, CreaNiveles &nivel){
	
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
	
	if(nivel.Colisiona(hitbox.RectDesplazado(pos,Vector2f(s,0.f)))){
		vel.x=0.f;
		choque=true;//devuelve true si choco con un muro solido
		break;
	}
	pos.x+=s;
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
		
		if(nivel.Colisiona(hitbox.RectDesplazado(pos,Vector2f(0.f,s)))){
			vel.y=0;
			choque=true;
			break;
		}
		pos.y+=s;
		restante-=s;
		
	}
	return choque;
}


FloatRect Entidad::Rect() const {
	return hitbox.Rect(pos);
}
