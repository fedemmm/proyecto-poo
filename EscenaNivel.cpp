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
#include "ObjetoTrampaFlechas.h"
using namespace sf;
using namespace std;

EscenaNivel::EscenaNivel(int partida, int nivel) : m_partida(partida), m_nivel(nivel) {
	
	// Tamaño de cada celda, para ubicar enemigos por celda y no por pixeles
	float p = 60.f;
	
	// Creacion del mapa, jugador y enemigos en funcion del nivel seleccionado
	// Para enemigos y flechas se utiliza unique_ptr para facilitar la tarea del delete y evitar problemas con los sprites al trabajar con el vector
	// Para jugador se usa unique_ptr para evitar que se pierdan sus sonidos cuando se pasa por copia una versión de jugador en el constructor (soundBuffer es un puntero)
	switch (m_nivel) {
		case 1: {
			m_crea_niveles.CargarNivel(1);
			m_jugador = make_unique<EntidadJugador>(3, 200.f, 120.f, m_crea_niveles, m_volumen_juego);
			m_enemigos.push_back(make_unique<EntidadEnemigo>(4*p, 8*p, m_crea_niveles));
			m_enemigos.push_back(make_unique<EntidadEnemigo>(25*p, 2*p , m_crea_niveles));
			break;
		}
		case 2: {
			m_crea_niveles.CargarNivel(2);
			m_jugador = make_unique<EntidadJugador>(3,150.f,960.f, m_crea_niveles, m_volumen_juego);
			m_enemigos.push_back(make_unique<EntidadEnemigo>(17*p,3*p, m_crea_niveles));
			m_enemigos.push_back(make_unique<EntidadEnemigo>(24*p,13*p , m_crea_niveles));
			m_enemigos.push_back(make_unique<EntidadEnemigo>(20*p,16*p , m_crea_niveles));
			break;
		}
		case 3: {
			m_crea_niveles.CargarNivel(3);
			m_jugador = make_unique<EntidadJugador>(3,1680.f,540.f, m_crea_niveles, m_volumen_juego);
			m_enemigos.push_back(make_unique<EntidadEnemigo>(24*p,6*p, m_crea_niveles));
			m_enemigos.push_back(make_unique<EntidadEnemigo>(17*p,10*p , m_crea_niveles));
			m_enemigos.push_back(make_unique<EntidadEnemigo>(15*p,16*p , m_crea_niveles));
			break;
		};
	}
	
	// Carga de Fondo
	m_textura_fondo.loadFromFile("Imagenes/fondo_piedra_gris_1920.png");
	m_sprite_fondo.setTexture(m_textura_fondo);
	m_sprite_fondo.setPosition(0,0);
	
	// Carga de datos del tiempo
	m_texto_tiempo.setFont(m_fuente_opciones);
	m_texto_tiempo.setCharacterSize(40);
	m_texto_tiempo.setFillColor(Color::White);
	m_texto_tiempo.setOutlineColor(Color::Black);
	m_texto_tiempo.setOutlineThickness(2);
	m_texto_tiempo.setPosition(885,70);
	
	// Carga del audio de recolectar moneda
	bufMoneda.loadFromFile("Audio/Moneda.wav");
	sonidoMoneda.setBuffer(bufMoneda);
	sonidoMoneda.setVolume(m_volumen_juego);
	
	// Carga de datos de vida y monedas
	m_textura_vida_llena.loadFromFile("Imagenes/corazon.png");
	m_textura_vida_vacia.loadFromFile("Imagenes/corazon_vacio.png");
	m_textura_moneda_llena.loadFromFile("Imagenes/moneda.png");
	m_textura_moneda_vacia.loadFromFile("Imagenes/moneda_vacia.png");	
	
	for (int i = 0; i < 3; i++) {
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
	
	// Actualizar musica
	ActualizarMusica(juego, "Audio/Escenas/EscenaNivel.ogg");
	
	// Actualizar el mapa, jugador, enemigos y flechas
	m_crea_niveles.Actualizar(dt);
	m_jugador->Actualizar(dt);
	for (unique_ptr<EntidadEnemigo> &enemigo : m_enemigos) enemigo->Actualizar(dt);
	for (unique_ptr<EntidadFlecha> &flecha : m_flechas) flecha->Actualizar(dt);
	
	// Actualizar tiempo
	m_tiempo_nivel += dt;
	int minutos = m_tiempo_nivel / 60;
	int segs = trunc(fmod(m_tiempo_nivel, 60.f));
	stringstream mensaje_tiempo;
	mensaje_tiempo<<setfill('0')<<setw(2)<<minutos<<":"<<setw(2)<<fixed<<setprecision(2)<<segs;
	m_texto_tiempo.setString(mensaje_tiempo.str());
	
	// dispara las trampas que tengan al jugador en su línea de visión
	DispararTrampas();
	
	// se verifica si el jugador eliminó un enemigo o se eliminó una flecha y luego se los elimino para que no le hagan daño
	VerificarAtaque();
	// Se verifica si se recolecta una moneda
	RecolectarMoneda();
	// Elimina todos los enemigos muertos
	EliminarEnemigosMuertos();
	// Elimina todas las flechas inactivas
	EliminarFlechasInactivas();
	
	// Verifica si el jugador recibió daño
	VerificarDanio();
	
	// Verifica si el jugador superó el nivel. En ese caso se pasa a EscenaGanador
	if(m_jugador->TerminoEntrarPuerta()){
		juego.CambiarEscena(new EscenaGanador(m_partida, m_nivel, m_monedas, m_tiempo_nivel));
	}
	
	// Verifica si el jugador murió. En ese caso se pasa a EscenaPerdedor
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
	
	// Dibujar fondo
	ventana.draw(m_sprite_fondo);
	
	// Dibujar el mapa, jugador, enemigos y flechas
	m_crea_niveles.Dibujar(ventana);
	m_jugador->Dibujar(ventana);
	for (unique_ptr<EntidadEnemigo> &enemigo : m_enemigos) enemigo->Dibujar(ventana);
	for (unique_ptr<EntidadFlecha> &flecha : m_flechas) flecha->Dibujar(ventana);
	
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

void EscenaNivel::VerificarDanio() {
	
	// Verifica si el personaje recibe algun daño, si lo recibe de cualquier fuente sale del bucle
	FloatRect caja = m_jugador->Rectangulo();
	
	for (unique_ptr<EntidadEnemigo> &enemigo : m_enemigos) {
		if (enemigo->EstaVivo() and enemigo->Rectangulo().intersects(caja)) {
			m_jugador->RecibirDanio();
			return;
		}
	}
	
	for (unique_ptr<EntidadFlecha> &flecha : m_flechas) {
		if (flecha->Activa() and flecha->Rectangulo().intersects(caja)) {
			m_jugador->RecibirDanio();
			flecha->Desactivar();
			return;
		}
	}
	
	if(m_jugador->TocaObjeto(caja, [](Objeto *objeto){ return objeto and objeto->EsPinche(); })) {
		m_jugador->RecibirDanio();
	}
}

void EscenaNivel::EliminarFlechasInactivas() {
	for (vector<unique_ptr<EntidadFlecha>>::iterator iterador = m_flechas.begin(); iterador != m_flechas.end(); ) {
		if (!(*iterador)->Activa())
			iterador = m_flechas.erase(iterador);
		else
			++iterador;
	}
}

void EscenaNivel::EliminarEnemigosMuertos() {
	for (vector<unique_ptr<EntidadEnemigo>>::iterator iterador = m_enemigos.begin(); iterador != m_enemigos.end(); ) {
		if (!(*iterador)->EstaVivo())
			iterador = m_enemigos.erase(iterador); // unique_ptr libera el enemigo solo
		else
			++iterador;
	}
}

void EscenaNivel::VerificarAtaque(){
	
	if(!m_jugador->EstaAtacando()) {
		m_ya_golpeo_muro=false;
		return;
	}
	
	FloatRect hitboxataque = m_jugador->HitboxAtaque();
	
	matrix<Objeto*> mapa = m_crea_niveles.ObtenerMapa();
	
	for (unique_ptr<EntidadEnemigo> &enemigo : m_enemigos){
		if(enemigo->Rectangulo().intersects(hitboxataque)) enemigo->Morir();
	}
	for (unique_ptr<EntidadFlecha> &flecha : m_flechas){
		if(flecha->Rectangulo().intersects(hitboxataque)) flecha->Desactivar();
	}
	
	if(m_ya_golpeo_muro) return; // Para q le gaste una "vida" al muro en cada atque y no lo rompa de una
	
	for(int i=0; i<32; i++){
		for(int j=0; j<18; j++){
			Objeto* objeto = m_crea_niveles.ObtenerObjeto(i, j);
			if(!objeto->EsFragil()) continue;
			
			FloatRect celda(i * tamanio, j * tamanio, tamanio, tamanio);
			if(celda.intersects(hitboxataque)){
				m_ya_golpeo_muro = true;
				if(objeto->RecibirGolpe()) m_crea_niveles.VaciarCelda(i, j);
				return;
			}
		}
	}
}

void EscenaNivel::RecolectarMoneda(){
	for(int i=0; i<32; i++){
		for(int j=0; j<18; j++){
			Objeto* objeto = m_crea_niveles.ObtenerObjeto(i, j);
			if(!objeto->EsMoneda()) continue;
			
			FloatRect celda(i * tamanio + 20.f, j * tamanio + 20.f, 20.f, 20.f);
			if(celda.intersects(m_jugador->Rectangulo())){
				m_monedas++;
				sonidoMoneda.play();
				m_crea_niveles.VaciarCelda(i, j);
				return;
			}
		}
	}
}



bool EscenaNivel::HayLineaDeVision(int colTrampa, int fila, int direccion, int colJugador){
	// Revisa las celdas entre la trampa y el jugador y da true si es que hay camino libre para q se dispare la flecha
	//en el for hago += direccion para que recorra la linea de vision hacia donde apunta la trampa
	for (int i = colTrampa + direccion; i != colJugador; i += direccion) {
		if (m_crea_niveles.ObtenerObjeto(i, fila)->EsSolido())
			return false;
	}
	return true;
}

void EscenaNivel::DispararTrampas() {
	FloatRect caja = m_jugador->Rectangulo();
	int colJugador = (caja.left + caja.width / 2) / tamanio;
	int filaJugador = (caja.top + caja.height / 2) / tamanio;
	
	for (int i = 0; i < 32; i++) {
		for (int j = 0; j < 18; j++) {
			Objeto* objeto = m_crea_niveles.ObtenerObjeto(i, j);
			if (!objeto->EsTrampaFlechas()) continue;
			
			ObjetoTrampaFlechas* trampa = static_cast<ObjetoTrampaFlechas*>(objeto);
			//claude: static cast es obligatorio para convertir el puntero objeto* en ObjetoTrampaFlechas*, para poder usar sus metodos
			if (!trampa->PuedeDisparar()) continue;
			if (filaJugador != j) continue;
			
			int direccion = trampa->Direccion();
			
			if ((colJugador - i) * direccion < 1) continue;
			
			if (m_crea_niveles.ObtenerObjeto(i + direccion, j)->EsSolido()) continue;
			if (!HayLineaDeVision(i, j, direccion, colJugador)) continue;
			
			trampa->Disparar();
			float y = j * tamanio + (tamanio - 20.f) / 2.f;			
			m_flechas.push_back(make_unique<EntidadFlecha>((i + direccion) * tamanio, y, direccion, m_crea_niveles));
		}
	}
}
