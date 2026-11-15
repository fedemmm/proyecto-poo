#ifndef ENTIDAD_H
#define ENTIDAD_H
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include "Posicion.h"
using namespace sf;
using namespace std;

class Entidad{
protected:
	Sprite spr;
	Vector2f vel{50.f,0.f};
	Vector2f pos;
public:
	Entidad(float x, float y);
	virtual ~Entidad() {}
	void Dibujar(RenderWindow &w);
	virtual void Actualizar(float dt)=0;
	Vector2f GetVel();
	void ModVel(float x,float y);
	Vector2f GetPos();
};

#endif
