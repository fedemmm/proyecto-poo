#include "EscenaInicio.h"
#include <sstream>
#include "EscenaMenuPrincipal.h"
using namespace sf;
using namespace std;

EscenaInicio::EscenaInicio(bool es_ingles) : m_es_ingles(es_ingles) {
	// Constructores
	ConstructorFondoYPersonaje("Imagenes/Escenas/EscenaInicio ", 1);
	vector<string> etiquetas;
	if (m_es_ingles) {
		etiquetas.push_back("Start");
	} else {
		etiquetas.push_back("Comenzar");
	}
	ConstructorTextoTituloYOpciones(etiquetas);
	// Fondo
	m_sprite_fondo.setPosition(0,-125);
	// Personaje
	m_sprite_personaje.setPosition(1315,805);
	m_sprite_personaje.setScale(-5,5);
	// Titulo
	m_titulo.setCharacterSize(200);
	m_titulo.setOutlineThickness(5);
	m_titulo.setPosition(960-m_titulo.getLocalBounds().width/2.f,300);
	// Opciones
	m_opciones[0].setCharacterSize(50);
	m_opciones[0].setOutlineThickness(4);
	m_opciones[0].setPosition(960-m_opciones[0].getLocalBounds().width/2.f,800);
}

void EscenaInicio::Actualizar(Juego &juego, float dt) {
	// Musica
	if (!m_musica_iniciada) {
		juego.ObtenerMusica().Reproducir("Audio/Escenas/EscenaGenerica.ogg", 100);
		m_musica_iniciada = true;
	}
	
	ActualizarFondoYPersonaje(dt);
	bool cambio_de_escena = ActualizarSeleccionDeOpciones(true);
	if (cambio_de_escena) {
		juego.CambiarEscena(new EscenaMenuPrincipal(m_es_ingles));
	}
	ActualizarColoresOpciones();
}

void EscenaInicio::Dibujar(RenderWindow &ventana) {
	DibujarFondoYPersonaje(ventana);
	DibujarTextoTituloYOpciones(ventana);
}
