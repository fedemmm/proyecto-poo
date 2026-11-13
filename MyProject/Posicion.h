#ifndef POSICION_H
#define POSICION_H
#include <SFML/system/vector2.hpp>
using namespace std;
using namespace sf;

class Posicion{
private: 
	Vector2f pos;
public:
	Poisicion(float x,float y);
	Vector2f getpos();
	Vector2f modpos();
};
#endif
