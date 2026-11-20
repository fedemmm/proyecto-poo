#include "Hitbox.h"
using namespace sf;
using namespace std;

Hitbox::Hitbox(float ancho, float alto, Vector2f desplazamiento)
	: ancho(ancho), alto(alto), desplazamiento(desplazamiento) {}

FloatRect Hitbox::Rect(Vector2f pos) const {
	return FloatRect(pos.x, pos.y, ancho, alto);
}

Vector2f Hitbox::PosSprite(Vector2f pos) const {
	return Vector2f(pos.x + desplazamiento.x, pos.y + desplazamiento.y);
}

FloatRect Hitbox::FranjaApoyo(Vector2f pos) const {
	// 1 px de alto justo debajo del borde inferior de la caja
	return FloatRect(pos.x, pos.y + alto, ancho, 1.f);
}

FloatRect Hitbox::RectDesplazado(Vector2f pos, Vector2f delta) const {
	return Rect(Vector2f(pos.x + delta.x, pos.y + delta.y));
}

float Hitbox::Ancho() const {
	return ancho;
}

float Hitbox::Alto() const {
	return alto;
}

Vector2f Hitbox::Desplazamiento() const {
	return desplazamiento;
}
