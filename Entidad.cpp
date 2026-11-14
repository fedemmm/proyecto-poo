#include "Entidad.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
using namespace std;
using namespace sf;

Posicion Entidad::GetPos(){
	return pos;
}
Vector2f Entidad::GetVel(){
	return vel;
}
Vector2f Entidad::ModVel(float x,float y){
	vel.x=x;
	vel.y=y;
}
void Entidad::Dibujar(RenderWindow &w){
	w.draw(spr);
}

Entidad::Entidad(float x, float y) : pos(x, y) {
	spr.setPosition(pos.GetPos());
}
