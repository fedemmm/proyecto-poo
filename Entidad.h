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
	Hitbox m_hitbox;
	Sprite m_sprite;
	Vector2f m_velocidad{0.f,0.f};
	Vector2f m_posicion;
public:
	Entidad(float x, float y, Hitbox hitbox);
	virtual ~Entidad() {}
	
	void Dibujar(RenderWindow &ventana);
	virtual void Actualizar(float dt, CreaNiveles &crea_niveles) = 0;
	
	Vector2f ObtenerVelocidad();
	Vector2f ObtenerPosicion();
	
	FloatRect Rectangulo() const;
	bool EnSuelo(CreaNiveles &crea_niveles) const;
	bool MoverEje(float dx, float dy, CreaNiveles &crea_niveles);
	
};

#endif
