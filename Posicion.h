#ifndef POSICION_H
#define POSICION_H
#include <SFML/system/vector2.hpp>
using namespace sf;
using namespace std;

class Posicion{
private: 
	Vector2f pos;
public:
	Posicion(float x,float y);
	Vector2f GetPos();
	Vector2f ModPos(float x,float y);
};
#endif
