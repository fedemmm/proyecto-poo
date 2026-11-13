#ifndef ENTIDAD_H
#define ENTIDAD_H
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include "Posicion.h"

class Entidad{
protected:
	Texture tex;
	Sprite spr;
	Vector2f vel;
	Posicion pos;
public:
	void dibujar();
	virtual void actualizar(RenderWindow &w)=0;
	Vector2f getvel();
	Vector2f modvel(float x,float y);
	Posicion getpos();
};

#endif
