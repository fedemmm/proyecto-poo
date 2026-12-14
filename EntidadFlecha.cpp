#include "EntidadFlecha.h"


EntidadFlecha::EntidadFlecha(float x, float y, float direccion, const CreaNiveles &crea_nivel)
	: Entidad(x, y, Hitbox(40.f, 20.f, Vector2f(-5.f, 0.f)), crea_nivel),
	m_direccion(direccion) {
	m_textura.loadFromFile("Imagenes/Flecha.png");
	m_sprite.setTexture(m_textura);
	if (m_direccion < 0) {
		m_sprite.setOrigin(50.f, 0.f);
		m_sprite.setScale(-1.f, 1.f);
	}
}

void EntidadFlecha::Actualizar(float dt) {
	if (!m_activa) return;
	if (MoverEje(m_direccion * velocidad * dt, 0.f))
		m_activa = false; // choco con un muro solido
}

bool EntidadFlecha::Activa(){
	return m_activa;
}
void EntidadFlecha::Desactivar(){
	m_activa=false;
}
