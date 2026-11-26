#include "EscenaPerdedor.h"
#include "Juego.h"
#include "EscenaNivel.h"

using namespace sf;
using namespace std;

EscenaPerdedor::EscenaPerdedor() {
	//Carga de fondo
	m_textura_fondo.loadFromFile("Imagenes/Textura fondo escena perdedor.png");
	m_sprite_fondo.setTexture(m_textura_fondo);
	m_sprite_fondo.setPosition(0.f, -250.f);
	//Carga de personaje
	m_textura_personaje.loadFromFile("Imagenes/Personaje/caido_izq.png");
	m_sprite_personaje.setTexture(m_textura_personaje);
	m_sprite_personaje.setPosition(650,690);
	m_sprite_personaje.setScale(6,6);
	// Fuente y panel
	m_fuente.loadFromFile("Fuente retro.ttf");
	m_titulo.setFont(m_fuente);
	m_titulo.setString("Derrota");
	m_titulo.setCharacterSize(48);
	m_titulo.setFillColor(Color::White);
	m_titulo.setOutlineColor(Color::Black);
	m_titulo.setOutlineThickness(3.5);
	
	float ancho_panel = m_titulo.getLocalBounds().width + 80;
	m_panel.setSize(Vector2f(ancho_panel, 400));
	m_panel.setPosition(1300, 350);
	m_panel.setFillColor(Color(20, 20, 30, 230));
	m_panel.setOutlineColor(Color::Black);
	m_panel.setOutlineThickness(10);
	
	CentrarEnPanel(m_titulo, 420);
	
	//Texto de las opciones
	for (size_t i=0; i<2; i++) {
		Text opcion;
		opcion.setFont(m_fuente);
		opcion.setString(m_etiquetas[i]);
		opcion.setCharacterSize(24);
		opcion.setOutlineColor(Color::Black);
		opcion.setOutlineThickness(2);
		m_opciones.push_back(opcion);
	}
	for (size_t i=0; i<m_opciones.size(); i++) {
		CentrarEnPanel(m_opciones[i], 575.f + i * 80.f);
	}
	ActualizarColoresOpciones();
}

void EscenaPerdedor::Actualizar(Juego &juego, float dt) {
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
			/*	case 1:
				juego->CambiarEscena(new Nivel(2));
				break;
				case Opcion::Salir:
				juego->CambiarEscena(new Menu);
				break; */
			}
		}
		m_tiempo_de_navegacion = 0.3;
	}
	ActualizarColoresOpciones();
}

void EscenaPerdedor::Dibujar(RenderWindow &ventana) {
	ventana.draw(m_sprite_fondo);
	ventana.draw(m_sprite_personaje);
	ventana.draw(m_panel);
	ventana.draw(m_titulo);
	for (size_t i=0; i<m_opciones.size(); i++) {
		ventana.draw(m_opciones[i]);
	}
}

void EscenaPerdedor::CentrarEnPanel(Text &texto, float y) {
	FloatRect caja = texto.getLocalBounds();
	float centro_x = m_panel.getPosition().x + m_panel.getSize().x / 2.f;
	texto.setOrigin(caja.left + caja.width / 2.f, caja.top + caja.height / 2.f);
	texto.setPosition(centro_x, y);
}

void EscenaPerdedor::ActualizarColoresOpciones() {
	for (size_t i = 0; i < m_opciones.size(); i++) {
		if (i==m_indice_seleccionado) {
			m_opciones[i].setFillColor(Color::Yellow);
		} else {
			m_opciones[i].setFillColor(Color::White);
		}
	}
}
