#include "Escena.h"
#include <sstream>
#include <fstream>
using namespace sf;
using namespace std;

Escena::Escena() {
	// Fuentes
	m_fuente_titulo.loadFromFile("Pixelmax-Regular.otf");
	m_fuente_opciones.loadFromFile("Fuente retro.ttf");
	// Idioma
	ifstream lectura("Opciones/Opciones.txt");
	if (!lectura.is_open()) {
		throw runtime_error("No se pudo abrir el archivo Opciones.txt");
	}
	string linea;
	getline(lectura, linea);
	size_t pos_idioma = linea.find("idioma_ingles=");
	m_es_ingles = stoi(linea.substr(pos_idioma + 14));
	// Musica
	getline(lectura, linea);
	size_t pos_vol_musica = linea.find("volumen_musica=");
	m_volumen_musica = stof(linea.substr(pos_vol_musica + 15));
	getline(lectura, linea);
	size_t pos_vol_juego = linea.find("volumen_juego=");
	m_volumen_juego = stof(linea.substr(pos_vol_juego + 14));
	lectura.close();
	// Para evitar pasar rapido de escenas al tocar Enter
	m_subir_presionada = Keyboard::isKeyPressed(m_subir);
	m_bajar_presionada = Keyboard::isKeyPressed(m_bajar);
	m_izquierda_presionada = Keyboard::isKeyPressed(m_izquierda);
	m_derecha_presionada = Keyboard::isKeyPressed(m_derecha);
	m_apretar_presionada = Keyboard::isKeyPressed(m_apretar);
}

void Escena::ConstructorFondoYPersonaje(string ruta_base_fondo, int cant_frames_fondo) {
	// Carga de fondo
	for (size_t i=0; i<cant_frames_fondo; i++) {
		stringstream ruta;
		ruta<<ruta_base_fondo<<i+1<<".png";
		Texture textura_fondo;
		textura_fondo.loadFromFile(ruta.str());
		m_frames_fondo.push_back(textura_fondo);
	}
	m_sprite_fondo.setTexture(m_frames_fondo[0]);
	// Carga de personaje
	for (size_t i=1; i<5; i++) {
		stringstream ruta;
		ruta<<"Imagenes/Escenas/respira_der_"<<i<<".png";
		Texture textura_personaje;
		textura_personaje.loadFromFile(ruta.str());
		m_frames_personaje.push_back(textura_personaje);
	}
	m_sprite_personaje.setTexture(m_frames_personaje[0]);
}

void Escena::ActualizarFondoYPersonaje(float dt) {
	// Fondo
	m_tiempo_frame_fondo += dt;
	if (m_tiempo_frame_fondo >= m_duracion_frame_fondo) {
		m_tiempo_frame_fondo -= m_duracion_frame_fondo;
		m_frame_actual_fondo = (m_frame_actual_fondo + 1)%m_frames_fondo.size();
		m_sprite_fondo.setTexture(m_frames_fondo[m_frame_actual_fondo]);
	}
	// Personaje
	m_tiempo_frame_personaje += dt;
	if (m_tiempo_frame_personaje >= m_duracion_frame_personaje) {
		m_tiempo_frame_personaje -= m_duracion_frame_personaje;
		m_frame_actual_personaje = (m_frame_actual_personaje + 1)%m_frames_personaje.size();
		m_sprite_personaje.setTexture(m_frames_personaje[m_frame_actual_personaje]);
	}
}

void Escena::DibujarFondoYPersonaje(RenderWindow &ventana) {
	// Fondo
	ventana.draw(m_sprite_fondo);
	// Personaje
	ventana.draw(m_sprite_personaje);
}

void Escena::ConstructorTextoTituloYOpciones(vector<string> etiquetas) {
	// Titulo
	m_fuente_titulo.loadFromFile("Pixelmax-Regular.otf");
	m_titulo.setFont(m_fuente_titulo);
	m_titulo.setString("Spedungeons");
	m_titulo.setFillColor(Color::White);
	m_titulo.setOutlineColor(Color::Black);
	// Opciones
	m_fuente_opciones.loadFromFile("Fuente retro.ttf");
	for (size_t i=0; i<etiquetas.size(); i++) {
		m_etiquetas.push_back(etiquetas[i]);
		Text opcion;
		opcion.setFont(m_fuente_opciones);
		opcion.setString(m_etiquetas[i]);
		opcion.setOutlineColor(Color::Black);
		m_opciones.push_back(opcion);
	}
}

void Escena::DibujarTextoTituloYOpciones(RenderWindow &ventana) {
	// Titulo
	ventana.draw(m_titulo);
	// Opciones
	for (size_t i = 0; i < m_opciones.size(); i++) {
		ventana.draw(m_opciones[i]);
	}
}

bool Escena::ActualizarSeleccionDeOpciones(bool vertical) {
	// Preseleccion y seleccion de opcion de salida
	if (vertical) {
		bool subir_ahora = Keyboard::isKeyPressed(m_subir);
		bool bajar_ahora = Keyboard::isKeyPressed(m_bajar);
		bool apretar_ahora = Keyboard::isKeyPressed(m_apretar);
		
		int total = m_opciones.size();
		int direccion = 0;
		if (subir_ahora and !m_subir_presionada) direccion = -1;
		else if (bajar_ahora and !m_bajar_presionada) direccion = 1;
		
		if (direccion != 0) {
			int candidato = m_indice_seleccionado;
			for (int i = 0; i < total; i++) {
				candidato = (candidato + direccion + total) % total;
				if (EsSeleccionable(candidato)) {
					m_indice_seleccionado = candidato;
					break;
				}
			}
		}
		
		bool cambio_de_escena = apretar_ahora and !m_apretar_presionada;
		m_subir_presionada = subir_ahora;
		m_bajar_presionada = bajar_ahora;
		m_apretar_presionada = apretar_ahora;
		
		return cambio_de_escena;
	} else {
		bool izquierda_ahora = Keyboard::isKeyPressed(m_izquierda);
		bool derecha_ahora = Keyboard::isKeyPressed(m_derecha);
		bool apretar_ahora = Keyboard::isKeyPressed(m_apretar);
		
		int total = m_opciones.size();
		int direccion = 0;
		if (izquierda_ahora and !m_izquierda_presionada) direccion = -1;
		else if (derecha_ahora and !m_derecha_presionada) direccion = 1;
		
		if (direccion != 0) {
			int candidato = m_indice_seleccionado;
			for (int i = 0; i < total; i++) {
				candidato = (candidato + direccion + total) % total;
				if (EsSeleccionable(candidato)) {
					m_indice_seleccionado = candidato;
					break;
				}
			}
		}
		
		bool cambio_de_escena = apretar_ahora and !m_apretar_presionada;
		m_izquierda_presionada = izquierda_ahora;
		m_derecha_presionada = derecha_ahora;
		m_apretar_presionada = apretar_ahora;
		
		return cambio_de_escena;
	}
}

void Escena::ConstructorPanel() {
	// Panel
	m_panel.setFillColor(Color(20, 20, 30, 230));
	m_panel.setOutlineColor(Color::Black);
	m_panel.setOutlineThickness(5);
}

void Escena::ActualizarMusica(Juego &juego, string ruta, float amplificador) {
	if (juego.ObtenerMusica().ObtenerPistaActual() == ruta and juego.ObtenerMusica().ObtenerVolumen() == m_volumen_musica) {
		m_musica_iniciada = true;
	} else if (juego.ObtenerMusica().ObtenerPistaActual() == ruta and juego.ObtenerMusica().ObtenerVolumen() != m_volumen_musica) {
		juego.ObtenerMusica().CambiarVolumen(m_volumen_musica * amplificador);
		m_musica_iniciada = true;
	}
	if (!m_musica_iniciada) {
		juego.ObtenerMusica().Reproducir(ruta, m_volumen_musica * amplificador);
		m_musica_iniciada = true;
	}
}

bool Escena::EsSeleccionable(int posible_indice) {return true;}

void Escena::ActualizarColoresOpciones() {
	for (size_t i = 0; i < m_opciones.size(); i++) {
		if (i==m_indice_seleccionado) {
			m_opciones[i].setFillColor(Color::Yellow);
		} else {
			m_opciones[i].setFillColor(Color::White);
		}
	}
}
