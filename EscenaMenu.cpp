#include "EscenaMenu.h"
#include <sstream>
#include "EscenaNivel.h"
using namespace sf;
using namespace std;

EscenaMenu::EscenaMenu() {
	//Carga de fondo
	for (size_t i=0; i<12; i++) {
		stringstream ruta;
		ruta<<"Imagenes/Pagina principal y menu/frame_01_"<<i<<".png";
		Texture textura_fondo;
		textura_fondo.loadFromFile(ruta.str());
		m_frames.push_back(textura_fondo);
	}
	m_sprite_fondo.setTexture(m_frames[0]);
	m_sprite_fondo.setPosition(0,0);
	m_sprite_fondo.setScale(1,1);
	// Titulo
	m_fuente_titulo.loadFromFile("Pixelmax-Regular.otf");
	m_titulo.setFont(m_fuente_titulo);
	m_titulo.setString("Spedungeons");
	m_titulo.setCharacterSize(100);
	m_titulo.setFillColor(Color::White);
	m_titulo.setOutlineColor(Color::Black);
	m_titulo.setOutlineThickness(5);
	m_titulo.setPosition(960-m_titulo.getLocalBounds().width/2.f,200);
	//Texto de las opciones
	m_fuente_opciones.loadFromFile("Fuente retro.ttf");
	for (size_t i=0; i<3; i++) {
		Text opcion;
		opcion.setFont(m_fuente_opciones);
		opcion.setString(m_etiquetas[i]);
		opcion.setCharacterSize(30);
		opcion.setOutlineColor(Color::Black);
		opcion.setOutlineThickness(2);
		m_opciones.push_back(opcion);
	}
	for (size_t i = 0; i < m_opciones.size(); i++) {
		m_opciones[i].setPosition(960-m_opciones[i].getLocalBounds().width/2.f,550.f + i * 100.f);
	}
	ActualizarColoresOpciones();
	// Panel
	m_panel.setSize(Vector2f{400, 300});
	m_panel.setPosition(960-200, 520);
	m_panel.setFillColor(Color(20, 20, 30, 230));
	m_panel.setOutlineColor(Color::Black);
	m_panel.setOutlineThickness(5);
}

void EscenaMenu::Actualizar(Juego &juego, float dt) {
	m_tiempo_frame += dt;
	if (m_tiempo_frame >= m_duracion_frame) {
		m_tiempo_frame -= m_duracion_frame;
		m_frame_actual = (m_frame_actual + 1)%m_frames.size();
		m_sprite_fondo.setTexture(m_frames[m_frame_actual]);
	}
	//preseleccion y seleccion de opcion de salida
	m_tiempo_de_navegacion -= dt;
	if (m_tiempo_de_navegacion <= 0) {
		if (Keyboard::isKeyPressed(m_subir)) {
			m_indice_seleccionado = (m_indice_seleccionado - 1 + m_opciones.size()) % m_opciones.size();
		} else if (Keyboard::isKeyPressed(m_bajar)) {
			m_indice_seleccionado = (m_indice_seleccionado + 1) % m_opciones.size();
		} else if (Keyboard::isKeyPressed(m_apretar)) {
			switch (m_indice_seleccionado) {
				case 0:
				juego.CambiarEscena(new EscenaNivel(1));
				break;
				/*
				case 1:
				juego->CambiarEscena(new Nivel(2));
				break;
				case Opcion::Salir:
				juego->CambiarEscena(new Menu);
				break;*/
			}
		}
		m_tiempo_de_navegacion = 0.3;
	}
	ActualizarColoresOpciones();
}

void EscenaMenu::Dibujar(RenderWindow &ventana) {
	ventana.draw(m_sprite_fondo);
	ventana.draw(m_titulo);
	ventana.draw(m_panel);
	for (size_t i=0; i<m_opciones.size(); i++) {
		ventana.draw(m_opciones[i]);
	}
}

void EscenaMenu::ActualizarColoresOpciones() {
	for (size_t i = 0; i < m_opciones.size(); i++) {
		if (i==m_indice_seleccionado) {
			m_opciones[i].setFillColor(Color::Yellow);
		} else {
			m_opciones[i].setFillColor(Color::White);
		}
	}
}
