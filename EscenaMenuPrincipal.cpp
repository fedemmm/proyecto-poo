#include "EscenaMenuPrincipal.h"
#include <sstream>
#include <fstream>
#include "EscenaNivel.h"
#include "EscenaCargarPartida.h"
#include "EscenaInicio.h"
#include "EscenaOpciones.h"
using namespace sf;
using namespace std;

EscenaMenuPrincipal::EscenaMenuPrincipal(bool es_ingles) : m_es_ingles(es_ingles) {
	// Constructor
	ConstructorFondoYPersonaje("Imagenes/Escenas/EscenaMenuPrincipal ", 1);
	vector<string> etiquetas;
	if (m_es_ingles) {
		etiquetas.push_back("New game");
		etiquetas.push_back("load game");
		etiquetas.push_back("Options");
		etiquetas.push_back("Exit");
	} else {
		etiquetas.push_back("Nueva partida");
		etiquetas.push_back("Cargar partida");
		etiquetas.push_back("Opciones");
		etiquetas.push_back("Salir");
	}
	ConstructorTextoTituloYOpciones(etiquetas);
	// Fondo
	m_sprite_fondo.setPosition(0,-125);
	// Personaje
	m_sprite_personaje.setPosition(1315,805);
	m_sprite_personaje.setScale(-5,5);
	// Titulo
	m_titulo.setCharacterSize(100);
	m_titulo.setOutlineThickness(5);
	m_titulo.setPosition(960-m_titulo.getLocalBounds().width/2.f,200);
	// Opciones
	for (size_t i = 0; i < m_opciones.size(); i++) {
		m_opciones[i].setCharacterSize(30);
		m_opciones[i].setOutlineThickness(2);
		m_opciones[i].setPosition(960-m_opciones[i].getLocalBounds().width/2.f,550.f + i * 100.f);
	}
	// Panel
	ConstructorPanel();
	m_panel.setSize(Vector2f{400, 400});
	m_panel.setPosition(960-200, 520);
	// Comprobar si las 3 partidas ya están iniciadas
	int partidas_iniciadas = 0;
	for (int i=1; i<4; i++) {
		string linea;
		stringstream ruta;
		ruta<<"Partidas/Partida "<<i<<".txt";
		ifstream lectura(ruta.str());
		getline(lectura, linea);
		size_t pos_completado = linea.find("completado=");
		if (linea[pos_completado + 11] - '0' == 1) {
			partidas_iniciadas++;
		}
		lectura.close();
	}
	m_nueva_partida_habilitada = !(partidas_iniciadas == 3);
	if (!m_nueva_partida_habilitada) {
		m_indice_seleccionado = 1;
	}
}

void EscenaMenuPrincipal::Actualizar(Juego &juego, float dt) {
	// Musica
	ActualizarMusica(juego, "Audio/Escenas/EscenaGenerica.ogg");
	
	ActualizarFondoYPersonaje(dt);
	bool cambio_de_escena = ActualizarSeleccionDeOpciones(true);
	if (cambio_de_escena) {
		switch (m_indice_seleccionado) {
		case 0:
			for(int i=1; i<4; i++) {
				string linea;
				stringstream ruta;
				ruta<<"Partidas/Partida "<<i<<".txt";
				ifstream lectura(ruta.str());
				if (!lectura.is_open()) {
					throw runtime_error("No se pudo abrir el archivo " + ruta.str());
				}
				getline(lectura, linea);
				size_t pos_completado = linea.find("completado=");
				lectura.close();
				if (linea[pos_completado + 11] - '0' == 0) {
					juego.CambiarEscena(new EscenaNivel(m_es_ingles, i, 1));
					break;
				}
			}
			return;
		case 1:
			juego.CambiarEscena(new EscenaCargarPartida(m_es_ingles));
			return;
		case 2:
			juego.CambiarEscena(new EscenaOpciones(m_es_ingles));
			return;
		case 3:
			juego.CambiarEscena(new EscenaInicio(m_es_ingles));
			return;
		}
	}
	ActualizarColoresOpciones();
}

void EscenaMenuPrincipal::Dibujar(RenderWindow &ventana) {
	DibujarFondoYPersonaje(ventana);
	ventana.draw(m_panel);
	DibujarTextoTituloYOpciones(ventana);	
}

void EscenaMenuPrincipal::ActualizarColoresOpciones() {
	for (size_t i = 0; i < m_opciones.size(); i++) {
		if (i == 0 and !m_nueva_partida_habilitada) {
			m_opciones[i].setFillColor(Color(150, 150, 150));
		} else if (i == m_indice_seleccionado) {
			m_opciones[i].setFillColor(Color::Yellow);
		} else {
			m_opciones[i].setFillColor(Color::White);
		}
	}
}

bool EscenaMenuPrincipal::EsSeleccionable(int posible_indice) {
	if (!m_nueva_partida_habilitada and posible_indice == 0) {
		return false;
	}
	return true;
}
