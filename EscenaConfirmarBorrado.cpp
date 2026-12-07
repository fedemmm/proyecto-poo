#include "EscenaConfirmarBorrado.h"
#include <sstream>
#include <fstream>
#include "EscenaCargarPartida.h"
using namespace sf;
using namespace std;

EscenaConfirmarBorrado::EscenaConfirmarBorrado(bool es_ingles, int partida) : m_es_ingles(es_ingles), m_partida(partida) {
	// Constructores
	ConstructorFondoYPersonaje("Imagenes/Escenas/EscenaCargarPartida ", 5);
	vector<string> etiquetas;
	if (m_es_ingles) {
		etiquetas.push_back("Confirm");
		etiquetas.push_back("Back");
	} else {
		etiquetas.push_back("Confirmar");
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
	m_panel.setSize(Vector2f{330, 220});
	m_panel.setPosition(960-165, 665);
	// Mensaje
	stringstream mensaje;
	if (m_es_ingles) {
		mensaje<<"Are you sure you want to delete game "<<m_partida<<"?";
	} else {
		mensaje<<"Seguro que quieres borrar la partida "<<m_partida<<"?";
	}
	m_mensaje.setFont(m_fuente_opciones);
	m_mensaje.setString(mensaje.str());
	m_mensaje.setCharacterSize(40);
	m_mensaje.setFillColor(Color(255,200,0));
	m_mensaje.setOutlineColor(Color::Black);
	m_mensaje.setOutlineThickness(2);
	m_mensaje.setPosition(960-m_mensaje.getLocalBounds().width/2.f,450.f);
	// Opciones
	for (size_t i = 0; i < m_opciones.size(); i++) {
		m_opciones[i].setCharacterSize(32);
		m_opciones[i].setOutlineThickness(1.5);
		m_opciones[i].setPosition(960-m_opciones[i].getLocalBounds().width/2.f,700.f + i * 100);
	}
	ActualizarColoresOpciones();
}

void EscenaConfirmarBorrado::Actualizar(Juego &juego, float dt) {
	// Musica
	ActualizarMusica(juego, "Audio/Escenas/EscenaGenerica.ogg");
	
	ActualizarFondoYPersonaje(dt);
	bool cambio_de_escena = ActualizarSeleccionDeOpciones(true);
	if (cambio_de_escena) {
		if (m_indice_seleccionado == 0) {
			vector<string> informacion;
			string linea;
			ifstream lectura("Partidas/Partida " + to_string(m_partida) + ".txt");
			if (!lectura.is_open()) {
				throw runtime_error("No se pudo abrir el archivo Partida " + to_string(m_partida) + ".txt");
			}
			while(getline(lectura, linea)) {
				informacion.push_back(linea);
			}
			lectura.close();
			size_t pos_completado = informacion[0].find("completado=");
			size_t pos_monedas = informacion[0].find("monedas=");
			size_t pos_tiempo = informacion[0].find("tiempo=");
			for (size_t i=0; i<informacion.size(); i++) {
				informacion[i].replace(pos_completado + 11, 1, "0");
				informacion[i].replace(pos_monedas + 8, 1, "0");
				informacion[i].erase(pos_tiempo + 7);
				informacion[i].insert(pos_tiempo + 7, "0");
			}
			ofstream escritura("Partidas/Partida " + to_string(m_partida) + ".txt");
			if (!escritura.is_open()) {
				throw runtime_error("No se pudo abrir el archivo Partida " + to_string(m_partida) + ".txt");
			}
			for(size_t i=0; i<informacion.size(); i++) {
				escritura<<informacion[i]<<endl;
			}
			escritura.close();
		}
		juego.CambiarEscena(new EscenaCargarPartida(m_es_ingles));
	}
	ActualizarColoresOpciones();
}

void EscenaConfirmarBorrado::Dibujar(RenderWindow &ventana) {
	DibujarFondoYPersonaje(ventana);
	ventana.draw(m_mensaje);
	ventana.draw(m_panel);
	DibujarTextoTituloYOpciones(ventana);
}
