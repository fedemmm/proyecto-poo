#include "Flecha.h"


Flecha::Flecha(float x, float y, float direccion, const CreaNiveles &crea_nivel)
	: Entidad(x, y, Hitbox(16.f, 4.f, Vector2f(0.f, 0.f)), crea_nivel),
	m_direccion(direccion) {
	m_textura.loadFromFile("Imagenes/Flecha.png");
	m_sprite.setTexture(m_textura);
}

void Flecha::Actualizar(float dt) {
	if (!m_activa) return;
	if (MoverEje(m_direccion * velocidad * dt, 0.f))
		m_activa = false; // choco con un muro solido
}

bool Flecha::Activa(){
	return m_activa;
}
void Flecha::Desactivar(){
	m_activa=false;
}
