#include "Nivel.h"
using namespace sf;
using namespace std;

Nivel::Nivel(int nivel):m_fondo("Imagenes/Textura fondo.png"),m_jugador(3,200.f,120.f) {
	m_crea_niveles.CargarNivel(nivel);
}

void Nivel::Actualizar(Juego &juego, float dt) {
	m_crea_niveles.Actualizar();
	m_jugador.Actualizar(dt,m_crea_niveles);
}

void Nivel::Dibujar(RenderWindow &ventana) {
	m_fondo.Dibujar(ventana);
	m_crea_niveles.Dibujar(ventana);
	m_jugador.Dibujar(ventana);
}
