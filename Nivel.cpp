#include "Nivel.h"

using namespace sf;
using namespace std;

Nivel::Nivel(int nivel):m_fondo("Imagenes/Textura fondo.png"),m_jugador(3,200.f,120.f, CargarYDevolver(m_crea_niveles, nivel)) {}

void Nivel::Actualizar(Juego &juego, float dt) {
	m_crea_niveles.Actualizar();
	m_jugador.Actualizar(dt);
	
	//antes de verificar daño se deben actualizar todas las entidades, asique deberia ir algo como: 
	// for (Enemigo *e : m_enemigos) e->Actualizar(dt);
	// for (Flecha *f : m_flechas) f->Actualizar(dt);
	//si hacemos eso hay que tener cuidado con los destructores de los vectores
	VerificarDanio();
}

void Nivel::Dibujar(RenderWindow &ventana) {
	m_fondo.Dibujar(ventana);
	m_crea_niveles.Dibujar(ventana);
	m_jugador.Dibujar(ventana);
}

void Nivel::VerificarDanio(){
	FloatRect caja= m_jugador.Rectangulo();
	
	for (Enemigo *e : m_enemigos) {
		if (e->Rectangulo().intersects(caja)) {
			m_jugador.RecibirDanio();
			return;
		}
	}
	
	for (Flecha *f : m_flechas) {
		if (f->Activa() && f->Rectangulo().intersects(caja)) {
			m_jugador.RecibirDanio();
			f->Desactivar();
			return;
		}
	}
	
	if(m_jugador.TocaObjeto(caja, [](Objeto *o){ return o && o->EsPinche(); })) {
		m_jugador.RecibirDanio();
	}
	
	//verifica si el personaje recibe algun daño y si recibe de cualquier fuente sale del bucle ya que no podria recibir de otra fuente
}
