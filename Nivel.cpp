#include "Nivel.h"
#include "Enemigo.h"
#include "Flecha.h"
#include "Jugador.h"
#include <iostream>
using namespace sf;
using namespace std;

Nivel::Nivel(int nivel):m_fondo("Imagenes/Textura fondo.png"),m_jugador(3,200.f,120.f, CargarYDevolver(m_crea_niveles, nivel)) {}

void Nivel::Actualizar(Juego &juego, float dt) {
	m_crea_niveles.Actualizar();
	m_jugador.Actualizar(dt);
	
	for (unique_ptr<Enemigo> &e : m_enemigos) e->Actualizar(dt);
	for (unique_ptr<Flecha> &f : m_flechas) f->Actualizar(dt);
	
	EliminarEnemigosMuertos();
	EliminarFlechasInactivas();
	//primero actualizo, luego elimino las flechas y enemigos que ya no deben estar, y despues verifico si el personaje recibe daño
	VerificarDanio();
	
	
	if(!m_jugador.EstaVivo()){
		
		//aca va la logica de lo que pasa cuando el jugador muere, deberiamos cambiar la escena
		cout<<"murio";
	}
}

void Nivel::Dibujar(RenderWindow &ventana) {
	m_fondo.Dibujar(ventana);
	m_crea_niveles.Dibujar(ventana);
	m_jugador.Dibujar(ventana);
	
	for (unique_ptr<Enemigo> &e : m_enemigos) e->Dibujar(ventana);
	for (unique_ptr<Flecha> &f : m_flechas) f->Dibujar(ventana);
}

void Nivel::VerificarDanio(){
	FloatRect caja= m_jugador.Rectangulo();
	
	for (unique_ptr<Enemigo> &e : m_enemigos) {
		if (e->EstaVivo() and e->Rectangulo().intersects(caja)) {
			m_jugador.RecibirDanio();
			return;
		}
	}
	
	for (unique_ptr<Flecha> &f : m_flechas) {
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


void Nivel::EliminarFlechasInactivas() {
	for (vector<unique_ptr<Flecha>>::iterator it = m_flechas.begin(); it != m_flechas.end(); ) {
		if (!(*it)->Activa())
			it = m_flechas.erase(it);
		else
			++it;
	}
}
void Nivel::EliminarEnemigosMuertos() {
	for (vector<unique_ptr<Enemigo>>::iterator it = m_enemigos.begin(); it != m_enemigos.end(); ) {
		if (!(*it)->EstaVivo())
			it = m_enemigos.erase(it);   // unique_ptr libera el enemigo solo
		else
			++it;
	}
}
