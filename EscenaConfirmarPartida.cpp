#include "EscenaConfirmarPartida.h"
#include <sstream>
#include "EscenaMenuSecundario.h"
#include "EscenaConfirmarBorrado.h"
#include "EscenaCargarPartida.h"
using namespace sf;
using namespace std;

EscenaConfirmarPartida::EscenaConfirmarPartida(bool es_ingles, int partida) : m_es_ingles(es_ingles), m_partida(partida) {
	// Constructor
	ConstructorFondoYPersonaje("Imagenes/Escenas/EscenaCargarPartida ", 5);
	vector<string> etiquetas;
	if (m_es_ingles) {
		etiquetas.push_back("Confirm game");
		etiquetas.push_back("Delete game");
		etiquetas.push_back("Back");
	} else {
		etiquetas.push_back("Confirmar partida");
		etiquetas.push_back("Borrar partida");
		etiquetas.push_back("Volver");
	}
	ConstructorTextoTituloYOpciones(etiquetas);
	// Fondo
	m_sprite_fondo.setPosition(-300,-125);
	// Personaje
	m_sprite_personaje.setPosition(190,605);
	m_sprite_personaje.setScale(5,5);
	// Titulo
	m_titulo.setCharacterSize(100);
	m_titulo.setOutlineThickness(5);
	m_titulo.setPosition(960-m_titulo.getLocalBounds().width/2.f,200);
	// Panel
	ConstructorPanel();
	m_panel.setSize(Vector2f{500, 330});
	m_panel.setPosition(960-250, 610);
	// Mensaje
	stringstream mensaje;
	if (m_es_ingles) {
		mensaje<<"Game "<<m_partida;
	} else {
		mensaje<<"Partida "<<m_partida;
	}
	m_mensaje.setFont(m_fuente_opciones);
	m_mensaje.setString(mensaje.str());
	m_mensaje.setCharacterSize(50);
	m_mensaje.setFillColor(Color(255,200,0));
	m_mensaje.setOutlineColor(Color::Black);
	m_mensaje.setOutlineThickness(2);
	m_mensaje.setPosition(960-m_mensaje.getLocalBounds().width/2.f,450.f);
	// Opciones
	for (size_t i = 0; i < m_opciones.size(); i++) {
		m_opciones[i].setCharacterSize(32);
		m_opciones[i].setOutlineThickness(1.5);
		m_opciones[i].setPosition(960-m_opciones[i].getLocalBounds().width/2.f,655.f + i * 100);
	}
	ActualizarColoresOpciones();
}

void EscenaConfirmarPartida::Actualizar(Juego &juego, float dt) {
	// Musica
	ActualizarMusica(juego, "Audio/Escenas/EscenaGenerica.ogg");
	
	ActualizarFondoYPersonaje(dt);
	bool cambio_de_escena = ActualizarSeleccionDeOpciones(true);
	if (cambio_de_escena) {
		switch (m_indice_seleccionado) {
		case 0:
			juego.CambiarEscena(new EscenaMenuSecundario(m_es_ingles, m_partida));
			return;
		case 1:
			juego.CambiarEscena(new EscenaConfirmarBorrado(m_es_ingles, m_partida));
			return;
		case 2:
			juego.CambiarEscena(new EscenaCargarPartida(m_es_ingles));
			return;
		}
	}
	ActualizarColoresOpciones();
}

void EscenaConfirmarPartida::Dibujar(RenderWindow &ventana) {
	DibujarFondoYPersonaje(ventana);
	ventana.draw(m_mensaje);
	ventana.draw(m_panel);
	DibujarTextoTituloYOpciones(ventana);
}
