#include "EscenaInicio.h"
#include <sstream>
#include "EscenaMenu.h"
using namespace sf;
using namespace std;

EscenaInicio::EscenaInicio() {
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
	m_titulo.setCharacterSize(200);
	m_titulo.setFillColor(Color::White);
	m_titulo.setOutlineColor(Color::Black);
	m_titulo.setOutlineThickness(5);
	m_titulo.setPosition(960-m_titulo.getLocalBounds().width/2.f,300);
	// Opcion
	m_fuente_opcion.loadFromFile("Fuente retro.ttf");
	m_opcion.setFont(m_fuente_opcion);
	m_opcion.setString("Comenzar");
	m_opcion.setCharacterSize(50);
	m_opcion.setFillColor(Color::Yellow);
	m_opcion.setOutlineColor(Color::Black);
	m_opcion.setOutlineThickness(4);
	m_opcion.setPosition(960-m_opcion.getLocalBounds().width/2.f,800);
}

void EscenaInicio::Actualizar(Juego &juego, float dt) {
	m_tiempo_frame += dt;
	if (m_tiempo_frame >= m_duracion_frame) {
		m_tiempo_frame -= m_duracion_frame;
		m_frame_actual = (m_frame_actual + 1)%m_frames.size();
		m_sprite_fondo.setTexture(m_frames[m_frame_actual]);
	}
	if (Keyboard::isKeyPressed(m_apretar)) {
		juego.CambiarEscena(new EscenaMenu);
	}
}

void EscenaInicio::Dibujar(RenderWindow &ventana) {
	ventana.draw(m_sprite_fondo);
	ventana.draw(m_titulo);
	ventana.draw(m_opcion);
}
