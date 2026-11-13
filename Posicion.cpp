#include "Posicion.h"
#include <SFML/system/vector2.hpp>

using namespace sf;
using namespace std;

Posicion::Posicion(float x,float y){
	pos.x=x;
	pos.y=y;
}
Posicion::getpos(){
	return pos;
}
Posicion::modpos(float x,float y){
	pos.x=x;
	pos.y=y;
}
