#include "Jugador.h"
#include <iostream>
using namespace std;
using namespace sf;

Jugador::Jugador(int vida,float x,float y):Entidad(x,y,Hitbox(40.f, 55.f, Vector2f(-8.f, -10.f))){
	m_vida=vida;
	m_quieto.loadFromFile("Imagenes/Caballero.png");
	m_sprite.setTexture(m_quieto);
}
int Jugador::ObtenerVida(){
	return m_vida;
}
void Jugador::ModificarVida(int vida){
	m_vida=vida;
}

void Jugador::Actualizar(float dt, CreaNiveles &crea_niveles) {
	const float velocidad_maxima = 300.f;
	const float aceleracion = 1000.f;
	const float gravedad = 1200.f;
	const float velocidad_caida_maxima = 5000.f;
	const float velocidad_salto = -400.f;
	
	
	// 1. ¿Está apoyado? Se consulta antes de mover nada
	bool en_suelo = EnSuelo(crea_niveles);
	
	// 2. Horizontal (igual que antes)
	float direccion = 0.f;
	if (Keyboard::isKeyPressed(Right)) direccion += 1.f;
	if (Keyboard::isKeyPressed(Left))  direccion -= 1.f;
	
	if (direccion != 0.f) {
		m_velocidad.x += direccion * aceleracion * dt;
		if (m_velocidad.x >  velocidad_maxima) m_velocidad.x = velocidad_maxima;
		if (m_velocidad.x < -velocidad_maxima) m_velocidad.x = -velocidad_maxima;
	} else {
		m_velocidad.x = 0.f;
	}
	
	// 3. Vertical: salto o gravedad
	if (en_suelo) {
		if (m_velocidad.y > 0.f) m_velocidad.y = 0.f;          // apoyado: no acumular caída
		if (Keyboard::isKeyPressed(Jump)) m_velocidad.y = velocidad_salto;
	} else {
		m_velocidad.y += gravedad * dt;
		if (m_velocidad.y > velocidad_caida_maxima) m_velocidad.y = velocidad_caida_maxima;
	}

	// 4. Mover eje por eje
	MoverEje(m_velocidad.x * dt, 0.f, crea_niveles);
	MoverEje(0.f, m_velocidad.y * dt, crea_niveles);
}
