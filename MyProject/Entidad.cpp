#include "Entidad.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>

using namespace std;
using namespace sf;

Entidad::getpos(){
	return pos;
}
Entidad::getvel(){
	return vel;
}
Entidad::modvel(float x,float y){
	vel.x=x;
	vel.y=y;
}
Entidad::dibujar(RenderWindow &w){
	w.draw(spr);
}

