#ifndef HITBOX_H
#define HITBOX_H
#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>
using namespace sf;
using namespace std;

class Hitbox{
private:
	float m_alto, m_ancho;
	Vector2f m_desplazamiento;
	
public:
	Hitbox(float ancho,float alto,Vector2f desplazamiento);
	FloatRect Rectangulo(Vector2f posicion) const;
	Vector2f PosicionSprite(Vector2f posicion) const;
	FloatRect FranjaDeApoyo(Vector2f posicion) const;
	FloatRect RectanguloDesplazado(Vector2f posicion, Vector2f delta) const;
	
	float ObtenerAncho() const;
	float ObtenerAlto() const;
	Vector2f ObtenerDesplazamiento() const;
};


#endif
