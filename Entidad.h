#ifndef ENTIDAD_H
#define ENTIDAD_H
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include "Hitbox.h"
#include "CreaNiveles.h"
using namespace sf;
using namespace std;

class Entidad{
protected:
	Hitbox hitbox;
	Sprite spr;
	Vector2f vel{0.f,0.f};
	Vector2f pos;
public:
	Entidad(float x, float y, Hitbox hb);
	virtual ~Entidad() {}
	
	void Dibujar(RenderWindow &w);
	virtual void Actualizar(float dt, CreaNiveles &nivel) = 0;
	
	Vector2f GetVel();
	Vector2f GetPos();
	
	FloatRect Rect() const;
	bool EnSuelo(CreaNiveles &nivel) const;
	bool MoverEje(float dx, float dy, CreaNiveles &nivel);
	
};

#endif
