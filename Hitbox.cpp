#include "Hitbox.h"
#include <SFML/Graphics/Rect.hpp>
using namespace sf;
using namespace std;

Hitbox::Hitbox(float ancho, float alto, Vector2f desplazamiento) : m_ancho(ancho), m_alto(alto), m_desplazamiento(desplazamiento) {}

FloatRect Hitbox::Rectangulo(Vector2f posicion) const {
	return FloatRect(posicion.x, posicion.y, m_ancho, m_alto);
}

Vector2f Hitbox::PosicionSprite(Vector2f posicion) const {
	return Vector2f(posicion.x + m_desplazamiento.x, posicion.y + m_desplazamiento.y);
}

FloatRect Hitbox::FranjaDeApoyo(Vector2f posicion) const {
	// 1 px de alto justo debajo del borde inferior de la caja
	return FloatRect(posicion.x, posicion.y + m_alto, m_ancho, 1.f);
}

FloatRect Hitbox::RectanguloDesplazado(Vector2f posicion, Vector2f delta) const {
	FloatRect Rect(posicion.x + delta.x, posicion.y + delta.y, m_ancho, m_alto);
	return Rect;
}

float Hitbox::ObtenerAncho() const {
	return m_ancho;
}

float Hitbox::ObtenerAlto() const {
	return m_alto;
}

Vector2f Hitbox::ObtenerDesplazamiento() const {
	return m_desplazamiento;
}
