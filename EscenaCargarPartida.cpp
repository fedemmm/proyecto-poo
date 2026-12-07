#include "EscenaCargarPartida.h"
#include <sstream>
#include <fstream>
#include <iomanip>
#include "EscenaMenuSecundario.h"
#include "EscenaMenuPrincipal.h"
#include "EscenaConfirmarPartida.h"
using namespace sf;
using namespace std;

EscenaCargarPartida::EscenaCargarPartida(bool es_ingles) : m_es_ingles(es_ingles) {
	// Constructores
	ConstructorFondoYPersonaje("Imagenes/Escenas/EscenaCargarPartida ", 5);
	vector<string> etiquetas;
	if (m_es_ingles) {
		etiquetas.push_back("Game 1");
		etiquetas.push_back("Game 2");
		etiquetas.push_back("Game 3");
		etiquetas.push_back("Back");
	} else {
		etiquetas.push_back("Partida 1");
		etiquetas.push_back("Partida 2");
		etiquetas.push_back("Partida 3");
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
	// Opciones
	for (size_t i = 0; i < m_opciones.size() - 1; i++) {
		m_opciones[i].setCharacterSize(50);
		m_opciones[i].setOutlineThickness(2);
		m_opciones[i].setPosition(460-m_opciones[i].getLocalBounds().width/2.f + i * 500.f,450.f);
	}
	m_opciones[3].setCharacterSize(35);
	m_opciones[3].setOutlineThickness(2);
	m_opciones[3].setPosition(960-m_opciones[3].getLocalBounds().width/2.f,900.f);
	// Información
	for (int i = 1; i <= 3; i++) {
		stringstream ruta;
		ruta<<"Partidas/Partida "<<i<<".txt";
		ifstream archin(ruta.str());
		if (!archin.is_open()) {
			throw runtime_error("No se pudo abrir el archivo " + ruta.str());
		}
		int niveles_completados = 0;
		int monedas_totales = 0;
		bool nivel1_completado = false;
		string linea;
		while (getline(archin, linea)) {
			// Lectura del número de nivel
			size_t pos_nivel = linea.find("nivel=");
			int nivel = linea[pos_nivel + 6] - '0';
			// Valor de "completado="
			size_t pos_completado = linea.find("completado=");
			int completado = linea[pos_completado + 11] - '0';
			// Valor de "monedas="
			size_t pos_monedas = linea.find("monedas=");
			int monedas = linea[pos_monedas + 8] - '0';
			
			if (nivel == 1) {
				nivel1_completado = (completado == 1);
			}
			if (completado == 1) {
				niveles_completados++;
				monedas_totales += monedas;
			}
		}
		archin.close();
		// Cálculo del porcentaje
		float porcentaje = niveles_completados * 20.f + monedas_totales * (40.f / 9.f);
		// Texto a mostrar
		Text informacion;
		informacion.setFont(m_fuente_opciones);
		informacion.setOutlineColor(Color::Black);
		if (!nivel1_completado) {
			if (m_es_ingles) {
				informacion.setString("empty");
			} else {
				informacion.setString("vacio");
			}
			informacion.setCharacterSize(32);
			informacion.setFillColor(Color::White);
			informacion.setOutlineThickness(1.5);
		} else {
			stringstream texto;
			texto<<fixed<<setprecision(2)<<porcentaje<<"%";
			informacion.setString(texto.str());
			informacion.setCharacterSize(32);
			informacion.setFillColor(Color::Yellow);
			informacion.setOutlineThickness(2);
		}
		// Posicion centrada debajo de la opcion correspondiente
		FloatRect caja_opcion = m_opciones[i - 1].getGlobalBounds();
		informacion.setPosition(caja_opcion.left + caja_opcion.width / 2.f
			- informacion.getLocalBounds().width / 2.f,
			caja_opcion.top + caja_opcion.height / 2.f + 75);
		m_informacion.push_back(informacion);
	}
	ActualizarColoresOpciones();
}

void EscenaCargarPartida::Actualizar(Juego &juego, float dt) {
	// Musica
	ActualizarMusica(juego, "Audio/Escenas/EscenaGenerica.ogg");
	
	ActualizarFondoYPersonaje(dt);
	bool cambio_de_escena = ActualizarSeleccionDeOpciones(false);
	if (cambio_de_escena) {
		switch (m_indice_seleccionado) {
		case 0:
			juego.CambiarEscena(new EscenaConfirmarPartida(m_es_ingles, 1));
			return;
		case 1:
			juego.CambiarEscena(new EscenaConfirmarPartida(m_es_ingles, 2));
			return;
		case 2:
			juego.CambiarEscena(new EscenaConfirmarPartida(m_es_ingles, 3));
			return;
		case 3:
			juego.CambiarEscena(new EscenaMenuPrincipal(m_es_ingles));
			return;
		}
	}
	ActualizarColoresOpciones();
}
void EscenaCargarPartida::Dibujar(RenderWindow &ventana) {
	DibujarFondoYPersonaje(ventana);
	DibujarTextoTituloYOpciones(ventana);
	for (size_t i=0; i<m_informacion.size(); i++) {
		ventana.draw(m_informacion[i]);
	}
}
