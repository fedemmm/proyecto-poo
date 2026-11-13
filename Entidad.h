#ifndef ENTIDAD_H
#define ENTIDAD_H
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include "Posicion.h"

class Entidad{
private:
	Texture tex;
	Sprite spr;
protected:
	Vector2f vel;
	Posicion pos;
public:
	virtual void dibujar()=0;
	virtual void actualizar();
	Vector2f getvel();
	Vector2f modvel(float x,float y);
	Posicion getpos();
};

#endif
