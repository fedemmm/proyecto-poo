#ifndef HITBOX_H
#define HITBOX_H
#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>
using namespace sf;
using namespace std;

class Hitbox{
private:
	float alto,ancho;
	Vector2f desplazamiento;
	
public:
	Hitbox(float m_ancho,float m_alto,Vector2f m_desp);
	FloatRect Rect(Vector2f pos) const;
	Vector2f PosSprite(Vector2f pos) const;
	FloatRect FranjaApoyo(Vector2f pos) const;
	FloatRect RectDesplazado(Vector2f pos, Vector2f delta) const;
	
	float Ancho() const;
	float Alto() const;
	Vector2f Desplazamiento() const;
};


#endif
