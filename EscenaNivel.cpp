#include "EscenaNivel.h"
#include "EntidadEnemigo.h"
#include "EntidadFlecha.h"
#include "EntidadJugador.h"
#include "EscenaPerdedor.h"
#include "EscenaGanador.h"
#include "Juego.h"
#include <SFML/Graphics/Rect.hpp>
#include "matrix"
#include <sstream>
#include <cmath>
#include <iomanip>
using namespace sf;
using namespace std;
EscenaNivel::EscenaNivel(int partida, int nivel): m_fondo("Imagenes/fondo_piedra_gris_1920.png"), m_partida(partida), m_nivel(nivel) {
	float p=60.f;//tamaño de cada celda, para ubicar enemigos por celda y no por pixeles
	switch (m_nivel) {
	case 1: {
		m_crea_niveles.CargarNivel(1);
		m_jugador = make_unique<EntidadJugador>(3,200.f,120.f, m_crea_niveles, m_volumen_juego);
		m_enemigos.push_back(make_unique<EntidadEnemigo>(4*p,8*p, m_crea_niveles));//make_unique hace que sea puntero de tipo unique ptr
		m_enemigos.push_back(make_unique<EntidadEnemigo>(25*p,2*p , m_crea_niveles));
		break;
	}
	case 2: {
		m_crea_niveles.CargarNivel(2);
		m_jugador = make_unique<EntidadJugador>(3,150.f,960.f, m_crea_niveles, m_volumen_juego);
		m_enemigos.push_back(make_unique<EntidadEnemigo>(17*p,3*p, m_crea_niveles));//make_unique hace que sea puntero de tipo unique ptr
		m_enemigos.push_back(make_unique<EntidadEnemigo>(24*p,13*p , m_crea_niveles));
		m_enemigos.push_back(make_unique<EntidadEnemigo>(20*p,16*p , m_crea_niveles));
		break;
	}
	}
	
	// Carga de datos de vida y monedas
	m_textura_vida_llena.loadFromFile("Imagenes/corazon.png");
	m_textura_vida_vacia.loadFromFile("Imagenes/corazon_vacio.png");
	m_textura_moneda_llena.loadFromFile("Imagenes/moneda.png");
	m_textura_moneda_vacia.loadFromFile("Imagenes/moneda_vacia.png");
	// Dato del tiempo
	m_texto_tiempo.setFont(m_fuente_opciones);
	m_texto_tiempo.setCharacterSize(40);
	m_texto_tiempo.setFillColor(Color::White);
	m_texto_tiempo.setOutlineColor(Color::Black);
	m_texto_tiempo.setOutlineThickness(2);
	m_texto_tiempo.setPosition(885,70);
	//carga de audio
	bufMoneda.loadFromFile("Audio/Moneda.wav");
	sonidoMoneda.setBuffer(bufMoneda);
	sonidoMoneda.setVolume(m_volumen_juego);
	
	
	for (int i=0; i<3; i++) {
		Sprite sprite_vida;
		sprite_vida.setTexture(m_textura_vida_llena);
		sprite_vida.setPosition(20 + 50 * i, 20);
		sprite_vida.setScale(0.15, 0.15);
		m_sprites_vidas.push_back(sprite_vida);
		
		Sprite sprite_moneda;
		sprite_moneda.setTexture(m_textura_moneda_vacia);
		sprite_moneda.setPosition(20 + 50 * i, 70);
		sprite_moneda.setScale(0.15, 0.15);
		m_sprites_monedas.push_back(sprite_moneda);
	}
	
}

void EscenaNivel::Actualizar(Juego &juego, float dt) {
	// Musica
	ActualizarMusica(juego, "Audio/Escenas/EscenaNivel.ogg");
	
	
	m_crea_niveles.Actualizar();
	m_jugador->Actualizar(dt);
	// Actualizar tiempo
	m_tiempo_nivel+=dt;
	int minutos = m_tiempo_nivel / 60;
	int segs  = trunc(fmod(m_tiempo_nivel, 60.f));
	stringstream mensaje_tiempo;
	mensaje_tiempo<<setfill('0')<<setw(2)<<minutos<<":"<<setw(2)<<fixed<<setprecision(2)<<segs;
	m_texto_tiempo.setString(mensaje_tiempo.str());
	
	for (unique_ptr<EntidadEnemigo> &e : m_enemigos) e->Actualizar(dt);
	for (unique_ptr<EntidadFlecha> &f : m_flechas) f->Actualizar(dt);
	
	VerificarAtaque();//verifico si el jugador elimino un enemigo o flecha y luego los elimino para que no le hagan daño innecesario
	RecolectarMoneda();
	
	EliminarEnemigosMuertos();
	//primero actualizo, luego elimino las flechas y enemigos que ya no deben estar, y despues verifico si el personaje recibe daño
	EliminarFlechasInactivas();
	
	if(m_jugador->TerminoEntrarPuerta()){
		juego.CambiarEscena(new EscenaGanador(m_partida, m_nivel, m_monedas, m_tiempo_nivel));
	}
	VerificarDanio();
	if(!m_jugador->EstaVivo()){
		juego.CambiarEscena(new EscenaPerdedor(m_partida, m_nivel));
	}
	
	//Actualizacion de datos de vida y monedas
	for (int i = m_jugador->ObtenerVida(); i<m_sprites_vidas.size(); i++) {
		m_sprites_vidas[i].setTexture(m_textura_vida_vacia);
	}
	for (int i = m_monedas; i>0; i--) {
		m_sprites_monedas[i-1].setTexture(m_textura_moneda_llena);
	}
}

void EscenaNivel::Dibujar(RenderWindow &ventana) {
	m_fondo.Dibujar(ventana);
	m_crea_niveles.Dibujar(ventana);
	m_jugador->Dibujar(ventana);
	
	for (unique_ptr<EntidadEnemigo> &e : m_enemigos) e->Dibujar(ventana);
	for (unique_ptr<EntidadFlecha> &f : m_flechas) f->Dibujar(ventana);
	//Dibujar dato de tiempo
	ventana.draw(m_texto_tiempo);
	//Dibujar de los datos de vida y monedas
	for (int i=0; i<m_sprites_vidas.size(); i++) {
		ventana.draw(m_sprites_vidas[i]);
	}
	for (int i=0; i<m_sprites_monedas.size(); i++) {
		ventana.draw(m_sprites_monedas[i]);
	}
}

void EscenaNivel::VerificarDanio(){
	FloatRect caja= m_jugador->Rectangulo();
	
	for (unique_ptr<EntidadEnemigo> &e : m_enemigos) {
		if (e->EstaVivo() and e->Rectangulo().intersects(caja)) {
			m_jugador->RecibirDanio();
			return;
		}
	}
	
	for (unique_ptr<EntidadFlecha> &f : m_flechas) {
		if (f->Activa() && f->Rectangulo().intersects(caja)) {
			m_jugador->RecibirDanio();
			f->Desactivar();
			return;
		}
	}
	
	if(m_jugador->TocaObjeto(caja, [](Objeto *o){ return o && o->EsPinche(); })) {
		m_jugador->RecibirDanio();
	}
	
	//verifica si el personaje recibe algun daño y si recibe de cualquier fuente sale del bucle ya que no podria recibir de otra fuente
}


void EscenaNivel::EliminarFlechasInactivas() {
	for (vector<unique_ptr<EntidadFlecha>>::iterator it = m_flechas.begin(); it != m_flechas.end(); ) {
		if (!(*it)->Activa())
			it = m_flechas.erase(it);
		else
			++it;
	}
}
void EscenaNivel::EliminarEnemigosMuertos() {
	for (vector<unique_ptr<EntidadEnemigo>>::iterator it = m_enemigos.begin(); it != m_enemigos.end(); ) {
		if (!(*it)->EstaVivo())
			it = m_enemigos.erase(it);   // unique_ptr libera el enemigo solo
		else
			++it;
	}
}

void EscenaNivel::VerificarAtaque(){
	if(!m_jugador->EstaAtacando()) {
		m_ya_golpeo_muro=false;
		return;
	}
	
	FloatRect hitboxataque = m_jugador->HitboxAtaque();
	
	matrix<Objeto*> mapa = m_crea_niveles.ObtenerMapa();
	
	for (unique_ptr<EntidadEnemigo> &e : m_enemigos){
		if(e->Rectangulo().intersects(hitboxataque)) e->Morir();
	}
	for (unique_ptr<EntidadFlecha> &f : m_flechas){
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
			if(celda.intersects(m_jugador->Rectangulo())){
				m_monedas++;
				sonidoMoneda.play();
				m_crea_niveles.VaciarCelda(i, j);
				return;
			}
		}
	}
	
	
}
