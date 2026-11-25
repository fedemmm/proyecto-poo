#include "EscenaGanador.h"
#include <cmath>
#include <iomanip>
#include <sstream>
#include <iostream>
#include <SFML/System/Vector2.hpp>
#include <SFML/System/Sleep.hpp>
using namespace sf;
using namespace std;

EscenaGanador::EscenaGanador(float tiempo, int monedas): m_tiempo(tiempo), m_monedas(monedas) {
	//Carga de fondo
	m_textura_fondo.loadFromFile("Imagenes/Textura fondo escena ganador v2.png");
	m_textura_fondo.setRepeated(true);
	m_sprite_fondo.setTexture(m_textura_fondo);
	m_sprite_fondo.setPosition(0.f, -250.f);
	//Carga de personaje
	for (size_t i=0; i<4; i++) {
		stringstream ruta;
		ruta<<"Imagenes/camina_der_"<<i+1<<".png";
		Texture textura_personaje;
		textura_personaje.loadFromFile(ruta.str());
		m_frames.push_back(textura_personaje);
	}
	m_sprite_personaje.setTexture(m_frames[0]);
	m_sprite_personaje.setPosition(350,662);
	m_sprite_personaje.setScale(6,6);
	
	// Fuente y panel
	m_fuente.loadFromFile("Fuente retro.ttf");
	m_titulo.setFont(m_fuente);
	m_titulo.setString("Nivel superado!");
	m_titulo.setCharacterSize(48);
	m_titulo.setFillColor(Color::White);
	m_titulo.setOutlineColor(Color::Black);
	m_titulo.setOutlineThickness(3.5);
	
	float ancho_panel = m_titulo.getLocalBounds().width + 80;
	m_panel.setSize(Vector2f(ancho_panel, 800));
	m_panel.setPosition(1100, 150);
	m_panel.setFillColor(Color(20, 20, 30, 230));
	m_panel.setOutlineColor(Color::Black);
	m_panel.setOutlineThickness(10);
	
	CentrarEnPanel(m_titulo, 250);
	
	m_texto_monedas.setFont(m_fuente);
	m_texto_monedas.setCharacterSize(24);
	m_texto_monedas.setFillColor(Color::White);
	m_texto_monedas.setOutlineColor(Color::Black);
	m_texto_monedas.setOutlineThickness(2);
	
	m_texto_tiempo.setFont(m_fuente);
	m_texto_tiempo.setCharacterSize(36);
	m_texto_tiempo.setFillColor(Color::White);
	m_texto_tiempo.setOutlineColor(Color::Black);
	m_texto_tiempo.setOutlineThickness(2);
	
	// 3 iconos de moneda
	float radio = 18.f;
	float separacion = 50.f;
	float centro_x = m_panel.getPosition().x + m_panel.getSize().x / 2.f;
	for (int i = 0; i < 3; i++) {
		CircleShape moneda(radio);
		moneda.setOrigin(radio, radio);
		moneda.setPosition(centro_x + (i - 1) * separacion, 500);
		moneda.setOutlineThickness(2);
		m_iconos_moneda.push_back(moneda);
	}
	
	ActualizarTextoMonedasYTiempo();

	//Texto de las opciones
	for (size_t i=0; i<3; i++) {
		Text opcion;
		opcion.setFont(m_fuente);
		opcion.setString(m_etiquetas[i]);
		opcion.setCharacterSize(24);
		opcion.setOutlineColor(Color::Black);
		opcion.setOutlineThickness(2);
		m_opciones.push_back(opcion);
	}
	for (size_t i = 0; i < m_opciones.size(); i++) {
		CentrarEnPanel(m_opciones[i], 650.f + i * 80.f);
	}
	ActualizarColoresOpciones();
}

void EscenaGanador::Actualizar(Juego &juego, float dt) {
	// Fondo: avanza y se envuelve con fmod
	float ancho_textura = m_textura_fondo.getSize().x;
	m_desplazamiento = fmod(m_desplazamiento + m_velocidad_fondo * dt, ancho_textura);
	m_sprite_fondo.setTextureRect(IntRect(m_desplazamiento, 0, m_textura_fondo.getSize().x, m_textura_fondo.getSize().y));
	// Personaje: cambia de frame en bucle
	m_tiempo_frame += dt;
	if (m_tiempo_frame >= m_duracion_frame) {
		m_tiempo_frame -= m_duracion_frame;
		m_frame_actual = (m_frame_actual + 1)%m_frames.size();
		m_sprite_personaje.setTexture(m_frames[m_frame_actual]);
	}
	//preseleccion y seleccion de opcion de salida
	m_tiempo_de_navegacion -= dt;
	if (m_tiempo_de_navegacion <= 0) {
		if (Keyboard::isKeyPressed(m_subir)) {
			m_indice_seleccionado = (m_indice_seleccionado - 1 + m_opciones.size()) % m_opciones.size();
		} else if (Keyboard::isKeyPressed(m_bajar)) {
			m_indice_seleccionado = (m_indice_seleccionado + 1) % m_opciones.size();
			/*	} else if (Keyboard::isKeyPressed(m_apretar)) {
			switch (m_indice_seleccionado) {
			case 0:
			juego->CambiarEscena(new Nivel(1));
			break;
			case 1:
			juego->CambiarEscena(new Nivel(2));
			break;
			case Opcion::Salir:
			juego->CambiarEscena(new Menu);
			break;*/
		}
		m_tiempo_de_navegacion = 0.15;
	}
	ActualizarColoresOpciones();
}

void EscenaGanador::Dibujar(RenderWindow &ventana) {
	ventana.draw(m_sprite_fondo);
	ventana.draw(m_sprite_personaje);
	ventana.draw(m_panel);
	ventana.draw(m_titulo);
	ventana.draw(m_texto_monedas);
	ventana.draw(m_texto_tiempo);
	for (size_t i=0; i<m_iconos_moneda.size(); i++) {
		ventana.draw(m_iconos_moneda[i]);
	}
	for (size_t i=0; i<m_opciones.size(); i++) {
		ventana.draw(m_opciones[i]);
	}
}

void EscenaGanador::CentrarEnPanel(Text &texto, float y) {
	FloatRect caja = texto.getLocalBounds();
	float centro_x = m_panel.getPosition().x + m_panel.getSize().x / 2.f;
	texto.setOrigin(caja.left + caja.width / 2.f, caja.top + caja.height / 2.f);
	texto.setPosition(centro_x, y);
}

void EscenaGanador::ActualizarTextoMonedasYTiempo() {
	// Color de cada moneda: dorada si se consiguió, gris si no
	for (int i = 0; i < 3; ++i) {
		if (i < m_monedas) {
			m_iconos_moneda[i].setFillColor(Color(255, 200, 40));
			m_iconos_moneda[i].setOutlineColor(Color(150, 100, 0));
		} else {
			m_iconos_moneda[i].setFillColor(Color(60, 60, 60));
			m_iconos_moneda[i].setOutlineColor(Color(100, 100, 100));
		}
	}
	
	m_texto_monedas.setString("Monedas: " + to_string(m_monedas) + " / 3");
	CentrarEnPanel(m_texto_monedas, 430);
	
	// Formato mm:ss.cc
	int minutos = m_tiempo / 60;
	float segs  = fmod(m_tiempo, 60.f);
	stringstream mensaje_tiempo;
	mensaje_tiempo<<"Tiempo: "<<setfill('0')<<setw(2)<<minutos<<":"<<setw(5)<<fixed<<setprecision(2)<<segs;
	m_texto_tiempo.setString(mensaje_tiempo.str());
	CentrarEnPanel(m_texto_tiempo, 350);
}

void EscenaGanador::ActualizarColoresOpciones() {
	for (size_t i = 0; i < m_opciones.size(); i++) {
		if (i==m_indice_seleccionado) {
			m_opciones[i].setFillColor(Color::Yellow);
		} else {
			m_opciones[i].setFillColor(Color::White);
		}
	}
}
