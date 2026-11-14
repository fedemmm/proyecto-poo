#include "Posicion.h"
#include <SFML/system/vector2.hpp>
using namespace sf;
using namespace std;

Posicion::Posicion(float x,float y){
	pos.x=x;
	pos.y=y;
}
Vector2f Posicion::GetPos(){
	return pos;
}
void Posicion::ModPos(float x,float y){
	pos.x=x;
	pos.y=y;
}
