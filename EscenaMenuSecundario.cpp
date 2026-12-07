#include "EscenaMenuSecundario.h"
#include <sstream>
#include "EscenaCargarNivel.h"
#include "EscenaMenuPrincipal.h"
using namespace sf;
using namespace std;

EscenaMenuSecundario::EscenaMenuSecundario(bool es_ingles, int partida) : m_es_ingles(es_ingles), m_partida(partida) {
	// Constructores
	ConstructorFondoYPersonaje("Imagenes/Escenas/EscenaMenuSecundario ", 1);
	vector<string> etiquetas;
	if (m_es_ingles) {
		etiquetas.push_back("Load level");
		etiquetas.push_back("Exit");
	} else {
		etiquetas.push_back("Cargar nivel");
		etiquetas.push_back("Salir");
	}
	ConstructorTextoTituloYOpciones(etiquetas);
	// Fondo
	m_sprite_fondo.setPosition(0,0);
	// Personaje
	m_sprite_personaje.setPosition(1545,622);
	m_sprite_personaje.setScale(-5,5);
	// Titulo
	m_titulo.setCharacterSize(100);
	m_titulo.setOutlineThickness(5);
	m_titulo.setPosition(960-m_titulo.getLocalBounds().width/2.f,200);
	// Opciones
	for (size_t i = 0; i < m_opciones.size(); i++) {
		m_opciones[i].setCharacterSize(30);
		m_opciones[i].setOutlineThickness(2);
		m_opciones[i].setPosition(960-m_opciones[i].getLocalBounds().width/2.f,600.f + i * 100.f);
	}
	ActualizarColoresOpciones();
	// Panel
	ConstructorPanel();
	m_panel.setSize(Vector2f{400, 220});
	m_panel.setPosition(960-200, 560);
}

void EscenaMenuSecundario::Actualizar(Juego &juego, float dt) {
	// Musica
	ActualizarMusica(juego, "Audio/Escenas/EscenaGenerica.ogg");
	
	ActualizarFondoYPersonaje(dt);
	bool cambio_de_escena = ActualizarSeleccionDeOpciones(true);
	if (cambio_de_escena) {
		switch (m_indice_seleccionado) {
		case 0:
			juego.CambiarEscena(new EscenaCargarNivel(m_es_ingles, m_partida));
			return;
		case 1:
			juego.CambiarEscena(new EscenaMenuPrincipal(m_es_ingles));
			return;
		}
	}
	ActualizarColoresOpciones();
}

void EscenaMenuSecundario::Dibujar(RenderWindow &ventana) {
	DibujarFondoYPersonaje(ventana);
	ventana.draw(m_panel);
	DibujarTextoTituloYOpciones(ventana);
}
