#include "EscenaCargarNivel.h"
#include <sstream>
#include <fstream>
#include <cmath>
#include <iomanip>
#include "EscenaNivel.h"
#include "EscenaMenuSecundario.h"
using namespace sf;
using namespace std;

EscenaCargarNivel::EscenaCargarNivel(bool es_ingles, int partida) : m_es_ingles(es_ingles), m_partida(partida) {
	// Constructores
	ConstructorFondoYPersonaje("Imagenes/Escenas/EscenaCargarNivel ", 6);
	vector<string> etiquetas;
	if (m_es_ingles) {
		etiquetas.push_back("Level 1");
		etiquetas.push_back("Level 2");
		etiquetas.push_back("Level 3");
		etiquetas.push_back("Exit");
	} else {
		etiquetas.push_back("Nivel 1");
		etiquetas.push_back("Nivel 2");
		etiquetas.push_back("Nivel 3");
		etiquetas.push_back("Salir");
	}
	ConstructorTextoTituloYOpciones(etiquetas);
	// Fondo
	m_sprite_fondo.setPosition(-250,-150);
	// Personaje
	m_sprite_personaje.setPosition(155,665);
	m_sprite_personaje.setScale(5,5);
	// Titulo
	m_titulo.setCharacterSize(100);
	m_titulo.setOutlineThickness(5);
	m_titulo.setPosition(960-m_titulo.getLocalBounds().width/2.f,200);
	// Opciones
	for (size_t i = 0; i < m_opciones.size() - 1; i++) {
		m_opciones[i].setCharacterSize(50);
		m_opciones[i].setOutlineThickness(2);
		m_opciones[i].setPosition(460-m_opciones[i].getLocalBounds().width/2.f + i * 500.f,450.f);
	}
	m_opciones[3].setCharacterSize(35);
	m_opciones[3].setOutlineThickness(2);
	m_opciones[3].setPosition(960-m_opciones[3].getLocalBounds().width/2.f, 900.f);
	// Información
	stringstream ruta;
	ruta<<"Partidas/Partida "<<m_partida<<".txt";
	ifstream archin(ruta.str());
	if (!archin.is_open()) {
		throw runtime_error("No se pudo abrir el archivo " + ruta.str());
	}
	string linea;
	while (getline(archin, linea)) {
		bool completado;
		int monedas;
		int tiempo;
		// Valor de "completado="
		size_t pos_completado = linea.find("completado=");
		completado = linea[pos_completado + 11] - '0';
		// Valor de "monedas="
		size_t pos_monedas = linea.find("monedas=");
		monedas = linea[pos_monedas + 8] - '0';
		// Valor de "tiempo="
		size_t pos_tiempo = linea.find("tiempo=");
		tiempo = stoi(linea.substr(pos_tiempo + 7));
		Datos dato;
		dato.completado = completado;
		dato.monedas = monedas;
		dato.tiempo = tiempo;
		m_datos.push_back(dato);
	}
	archin.close();
	// Texto a mostrar y posicion centrada debajo de cada opcion
	for (size_t i=0; i<m_opciones.size()-1; i++) {
		bool nivel_completado = m_datos[i].completado;
		bool desbloqueado = (i == 0) or m_datos[i-1].completado;
		FloatRect caja_opcion = m_opciones[i].getGlobalBounds();
		float centro_x = caja_opcion.left + caja_opcion.width / 2.f;
		float y_base = caja_opcion.top + caja_opcion.height / 2.f + 75;
		
		if (nivel_completado) {
			Text monedas;
			monedas.setFont(m_fuente_opciones);
			monedas.setCharacterSize(36);
			monedas.setFillColor(Color::White);
			monedas.setOutlineColor(Color::Black);
			monedas.setOutlineThickness(1.5);
			if (m_es_ingles) {
				monedas.setString("Coins: " + to_string(m_datos[i].monedas) + " / 3");
			} else {
				monedas.setString("Monedas: " + to_string(m_datos[i].monedas) + " / 3");
			}			
			monedas.setPosition(centro_x - monedas.getLocalBounds().width / 2.f, y_base);
			m_informacion.push_back(monedas);
			
			int minutos = (int)(m_datos[i].tiempo / 60.f);
			float segs = fmod(m_datos[i].tiempo, 60.f);
			stringstream mensaje_tiempo;
			if (m_es_ingles) {
				mensaje_tiempo<<"Time: "<<setfill('0')<<setw(2)<<minutos<<":"<<setw(5)<<fixed<<setprecision(2)<<segs;
			} else {
				mensaje_tiempo<<"Tiempo: "<<setfill('0')<<setw(2)<<minutos<<":"<<setw(5)<<fixed<<setprecision(2)<<segs;
			}
			Text tiempo;
			tiempo.setFont(m_fuente_opciones);
			tiempo.setCharacterSize(36);
			tiempo.setFillColor(Color::White);
			tiempo.setOutlineColor(Color::Black);
			tiempo.setOutlineThickness(1.5);
			tiempo.setString(mensaje_tiempo.str());
			tiempo.setPosition(centro_x - tiempo.getLocalBounds().width / 2.f, y_base + 55);
			m_informacion.push_back(tiempo);
			
		} else {
			Text informacion;
			informacion.setFont(m_fuente_opciones);
			informacion.setOutlineColor(Color::Black);
			informacion.setCharacterSize(28);
			informacion.setFillColor(Color::White);
			informacion.setOutlineThickness(1);
			if (desbloqueado and m_es_ingles) {
				informacion.setString("New");
			} else if (desbloqueado and !m_es_ingles) {
				informacion.setString("Nuevo");
			} else if (!desbloqueado and m_es_ingles) {
				informacion.setString("Locked");
			} else if (!desbloqueado and !m_es_ingles) {
				informacion.setString("Bloqueado");
			}
			informacion.setPosition(centro_x - informacion.getLocalBounds().width / 2.f, y_base);
			m_informacion.push_back(informacion);
		}
	}
	ActualizarColoresOpciones();
}

void EscenaCargarNivel::Actualizar(Juego &juego, float dt) {
	// Musica
	ActualizarMusica(juego, "Audio/Escenas/EscenaGenerica.ogg");
	
	ActualizarFondoYPersonaje(dt);
	bool cambio_de_escena = ActualizarSeleccionDeOpciones(false);
	if (cambio_de_escena) {
		switch (m_indice_seleccionado) {
		case 0:
			juego.CambiarEscena(new EscenaNivel(m_es_ingles, m_partida, 1));
			return;
		case 1:
			juego.CambiarEscena(new EscenaNivel(m_es_ingles, m_partida, 2));
			return;
		case 2:
			juego.CambiarEscena(new EscenaNivel(m_es_ingles, m_partida, 3));
			return;
		case 3:
			juego.CambiarEscena(new EscenaMenuSecundario(m_es_ingles, m_partida));
			return;
		}
	}
	ActualizarColoresOpciones();
}

void EscenaCargarNivel::Dibujar(RenderWindow &ventana) {
	DibujarFondoYPersonaje(ventana);
	DibujarTextoTituloYOpciones(ventana);
	for (size_t i = 0; i < m_informacion.size(); i++) {
		ventana.draw(m_informacion[i]);
	}
}

void EscenaCargarNivel::ActualizarColoresOpciones() {
	for (size_t i = 0; i < m_opciones.size(); i++) {
		bool desbloqueado = (i == 0) or (i == 3) or m_datos[i-1].completado;
		if (!desbloqueado) {
			m_opciones[i].setFillColor(Color(150, 150, 150));
		} else if (i == m_indice_seleccionado) {
			m_opciones[i].setFillColor(Color::Yellow);
		} else {
			m_opciones[i].setFillColor(Color::White);
		}
	}
}

bool EscenaCargarNivel::EsSeleccionable(int posible_indice) {
	return posible_indice == 0 or (posible_indice == 3) or m_datos[posible_indice-1].completado;
}
