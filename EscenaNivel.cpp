#include "EscenaNivel.h"
#include "Enemigo.h"
#include "Flecha.h"
#include "Jugador.h"
#include "EscenaPerdedor.h"
#include "EscenaGanador.h"
#include "Juego.h"
#include <SFML/Graphics/Rect.hpp>
#include "matrix"
using namespace sf;
using namespace std;

EscenaNivel::EscenaNivel(int partida, int nivel):m_fondo("Imagenes/fondo_piedra_gris_1920.png"),m_jugador(3,200.f,120.f, CargarYDevolver(m_crea_niveles, nivel)),m_partida(partida),m_nivel(nivel) {
	float p=60.f;//tamaño de cada celda, para ubicar enemigos por celda y no por pixeles
	
	m_enemigos.push_back(make_unique<Enemigo>(4*p,8*p, m_crea_niveles));//make_unique hace que sea puntero de tipo unique ptr
	m_enemigos.push_back(make_unique<Enemigo>(25*p,2*p , m_crea_niveles));
	
}

void EscenaNivel::Actualizar(Juego &juego, float dt) {
	m_crea_niveles.Actualizar();
	m_jugador.Actualizar(dt);
	m_tiempo_nivel+=dt;
	for (unique_ptr<Enemigo> &e : m_enemigos) e->Actualizar(dt);
	for (unique_ptr<Flecha> &f : m_flechas) f->Actualizar(dt);
	
	VerificarAtaque();//verifico si el jugador elimino un enemigo o flecha y luego los elimino para que no le hagan daño innecesario
	RecolectarMoneda();
	
	EliminarEnemigosMuertos();
	//primero actualizo, luego elimino las flechas y enemigos que ya no deben estar, y despues verifico si el personaje recibe daño
	EliminarFlechasInactivas();
	
	if(m_jugador.TerminoEntrarPuerta()){
		juego.CambiarEscena(new EscenaGanador(m_partida,m_nivel, 1,m_tiempo_nivel));
	}
	VerificarDanio();
	if(!m_jugador.EstaVivo()){
		juego.CambiarEscena(new EscenaPerdedor(m_partida, m_nivel));
	}
}

void EscenaNivel::Dibujar(RenderWindow &ventana) {
	m_fondo.Dibujar(ventana);
	m_crea_niveles.Dibujar(ventana);
	m_jugador.Dibujar(ventana);
	
	for (unique_ptr<Enemigo> &e : m_enemigos) e->Dibujar(ventana);
	for (unique_ptr<Flecha> &f : m_flechas) f->Dibujar(ventana);
	
}

void EscenaNivel::VerificarDanio(){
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


void EscenaNivel::EliminarFlechasInactivas() {
	for (vector<unique_ptr<Flecha>>::iterator it = m_flechas.begin(); it != m_flechas.end(); ) {
		if (!(*it)->Activa())
			it = m_flechas.erase(it);
		else
			++it;
	}
}
void EscenaNivel::EliminarEnemigosMuertos() {
	for (vector<unique_ptr<Enemigo>>::iterator it = m_enemigos.begin(); it != m_enemigos.end(); ) {
		if (!(*it)->EstaVivo())
			it = m_enemigos.erase(it);   // unique_ptr libera el enemigo solo
		else
			++it;
	}
}

void EscenaNivel::VerificarAtaque(){
	if(!m_jugador.EstaAtacando()) {
		m_ya_golpeo_muro=false;
		return;
	}
	
	FloatRect hitboxataque= m_jugador.HitboxAtaque();
	
	matrix<Objeto*> mapa= m_crea_niveles.ObtenerMapa();
	
	for (unique_ptr<Enemigo> &e : m_enemigos){
		if(e->Rectangulo().intersects(hitboxataque)) e->Morir();
	}
	for (unique_ptr<Flecha> &f : m_flechas){
		if(f->Rectangulo().intersects(hitboxataque)) f->Desactivar();
	}
	
	if(m_ya_golpeo_muro) return;//para q le gaste una "vida" al muro en cada atque y no lo rompa de una
	
	for(int i=0; i<32; i++){
		for(int j=0; j<18; j++){
			Objeto* o = m_crea_niveles.ObtenerObjeto(i, j);
			if(!o->EsFragil()) continue;
			
			FloatRect celda(i*tamanio, j*tamanio, tamanio, tamanio);
			if(celda.intersects(hitboxataque)){
				m_ya_golpeo_muro = true;
				if(o->RecibirGolpe()) m_crea_niveles.VaciarCelda(i, j);
				return;
			}
		}
	}
}

void EscenaNivel::RecolectarMoneda(){
	for(int i=0; i<32; i++){
		for(int j=0; j<18; j++){
			Objeto* o = m_crea_niveles.ObtenerObjeto(i, j);
			if(!o->EsMoneda()) continue;
			
			FloatRect celda(i*tamanio+20.f, j*tamanio+20.f, 20.f, 20.f);
			if(celda.intersects(m_jugador.Rectangulo())){
				m_monedas++;
				m_crea_niveles.VaciarCelda(i, j);
				return;
			}
		}
	}
	
	
}
