#include "EscenaOpciones.h"
#include "EscenaMenuPrincipal.h"
#include <fstream>
using namespace sf;
using namespace std;

EscenaOpciones::EscenaOpciones() {
	// Lectura del archivo opciones.txt
	ifstream lectura("Opciones/Opciones.txt");
	if (!lectura.is_open()) {
		throw runtime_error("No se pudo abrir el archivo Opciones.txt");
	}
	string linea;
	while(getline(lectura, linea)) {
		m_informacion.push_back(linea);
	}
	lectura.close();
	// Constructores
	ConstructorFondoYPersonaje("Imagenes/Escenas/EscenaOpciones ", 1);
	vector<string> etiquetas;
	if (m_es_ingles) {
		etiquetas.push_back("Music volume:");
		etiquetas.push_back("Game volume:");
		etiquetas.push_back("Language:");
		etiquetas.push_back("Save changes and exit");
	} else {
		etiquetas.push_back("Volumen musica:");
		etiquetas.push_back("Volumen juego:");
		etiquetas.push_back("Lenguaje:");
		etiquetas.push_back("Guardar cambios y salir");
	}
	ConstructorTextoTituloYOpciones(etiquetas);
	// Fondo
	m_sprite_fondo.setPosition(0,-150);
	// Personaje
	m_sprite_personaje.setPosition(250,675);
	m_sprite_personaje.setScale(5,5);
	// Titulo
	m_titulo.setCharacterSize(100);
	m_titulo.setOutlineThickness(5);
	m_titulo.setPosition(960-m_titulo.getLocalBounds().width/2.f,200);
	// Opciones
	for (size_t i = 0; i < m_opciones.size(); i++) {
		m_opciones[i].setCharacterSize(30);
		m_opciones[i].setOutlineThickness(2);
		m_opciones[i].setPosition(700,550.f + i * 100.f);
	}
	m_opciones[3].setPosition(960-m_opciones[3].getLocalBounds().width/2.f, 550 + 3 * 100.f);
	ActualizarColoresOpciones();
	// Volumen Musica
	m_indice_volumen_musica_seleccionado = m_volumen_musica / 5;
	m_texto_volumen_musica.setFont(m_fuente_opciones);
	m_texto_volumen_musica.setString(to_string(m_volumen_musica));
	m_texto_volumen_musica.setFillColor(Color::White);
	m_texto_volumen_musica.setOutlineColor(Color::Black);
	m_texto_volumen_musica.setCharacterSize(30);
	m_texto_volumen_musica.setOutlineThickness(2);
	m_texto_volumen_musica.setPosition(1150-m_texto_volumen_musica.getLocalBounds().width/2.f,550.f + 0 * 100.f);
	// Volumen juego
	m_indice_volumen_juego_seleccionado = m_volumen_juego / 5;
	m_texto_volumen_juego.setFont(m_fuente_opciones);
	m_texto_volumen_juego.setString(to_string(m_volumen_juego));
	m_texto_volumen_juego.setFillColor(Color::White);
	m_texto_volumen_juego.setOutlineColor(Color::Black);
	m_texto_volumen_juego.setCharacterSize(30);
	m_texto_volumen_juego.setOutlineThickness(2);
	m_texto_volumen_juego.setPosition(1150-m_texto_volumen_juego.getLocalBounds().width/2.f,550.f + 1 * 100.f);
	// Idioma
	m_indice_idioma_seleccionado = m_es_ingles;
	m_texto_idioma.setFont(m_fuente_opciones);
	if (m_es_ingles) {
		m_texto_idioma.setString("English");
	} else {
		m_texto_idioma.setString("Espanol");
	}
	m_texto_idioma.setFillColor(Color::White);
	m_texto_idioma.setOutlineColor(Color::Black);
	m_texto_idioma.setCharacterSize(30);
	m_texto_idioma.setOutlineThickness(2);
	m_texto_idioma.setPosition(1150-m_texto_idioma.getLocalBounds().width/2.f,550.f + 2 * 100.f);
	// Panel
	ConstructorPanel();
	m_panel.setSize(Vector2f{600, 400});
	m_panel.setPosition(960-300, 510);
}

void EscenaOpciones::Actualizar(Juego &juego, float dt) {
	ActualizarFondoYPersonaje(dt);
	bool cambio_de_escena = ActualizarSeleccionDeOpciones(true);
	switch (m_indice_seleccionado) {
	case 0: {
		bool izquierda_ahora = Keyboard::isKeyPressed(m_izquierda);
		bool derecha_ahora = Keyboard::isKeyPressed(m_derecha);
		
		int direccion = 0;
		if (izquierda_ahora and !m_izquierda_presionada) direccion = -1;
		else if (derecha_ahora and !m_derecha_presionada) direccion = 1;
		
		if (direccion != 0) {
			int candidato = m_indice_volumen_musica_seleccionado;
			for (int i = 0; i < 21; i++) {
				candidato = (candidato + direccion + 21) % 21;
				if (EsSeleccionable(candidato)) {
					m_indice_volumen_musica_seleccionado = candidato;
					break;
				}
			}
		}
		m_izquierda_presionada = izquierda_ahora;
		m_derecha_presionada = derecha_ahora;
		
		size_t pos_vol_musica = m_informacion[1].find("volumen_musica=");
		m_informacion[1].erase(pos_vol_musica + 15);
		m_informacion[1].insert(pos_vol_musica + 15, to_string(m_indice_volumen_musica_seleccionado * 5));
		
		ofstream escritura("Opciones/Opciones.txt");
		if (!escritura.is_open()) {
			throw runtime_error("No se pudo abrir el archivo Opciones.txt");
		}
		for (int i = 0; i < m_informacion.size(); i++) {
			escritura<<m_informacion[i]<<endl;
		}
		escritura.close();
		
		m_texto_volumen_musica.setString(to_string(m_indice_volumen_musica_seleccionado * 5));
		m_texto_volumen_musica.setPosition(1150-m_texto_volumen_musica.getLocalBounds().width/2.f,550.f + 0 * 100.f);
		break;
	}
	case 1: {
		bool izquierda_ahora = Keyboard::isKeyPressed(m_izquierda);
		bool derecha_ahora = Keyboard::isKeyPressed(m_derecha);
		
		int direccion = 0;
		if (izquierda_ahora and !m_izquierda_presionada) direccion = -1;
		else if (derecha_ahora and !m_derecha_presionada) direccion = 1;
		
		if (direccion != 0) {
			int candidato = m_indice_volumen_juego_seleccionado;
			for (int i = 0; i < 21; i++) {
				candidato = (candidato + direccion + 21) % 21;
				if (EsSeleccionable(candidato)) {
					m_indice_volumen_juego_seleccionado = candidato;
					break;
				}
			}
		}
		m_izquierda_presionada = izquierda_ahora;
		m_derecha_presionada = derecha_ahora;
		
		size_t pos_vol_juego = m_informacion[2].find("volumen_juego=");
		m_informacion[2].erase(pos_vol_juego + 14);
		m_informacion[2].insert(pos_vol_juego + 14, to_string(m_indice_volumen_juego_seleccionado * 5));
		
		ofstream escritura("Opciones/Opciones.txt");
		if (!escritura.is_open()) {
			throw runtime_error("No se pudo abrir el archivo Opciones.txt");
		}
		for (int i = 0; i < m_informacion.size(); i++) {
			escritura<<m_informacion[i]<<endl;
		}
		escritura.close();
		
		m_texto_volumen_juego.setString(to_string(m_indice_volumen_juego_seleccionado * 5));
		m_texto_volumen_juego.setPosition(1150-m_texto_volumen_juego.getLocalBounds().width/2.f,550.f + 1 * 100.f);
		break;
	}
	case 2: {
		bool izquierda_ahora = Keyboard::isKeyPressed(m_izquierda);
		bool derecha_ahora = Keyboard::isKeyPressed(m_derecha);
		
		int direccion = 0;
		if (izquierda_ahora and !m_izquierda_presionada) direccion = -1;
		else if (derecha_ahora and !m_derecha_presionada) direccion = 1;
		
		if (direccion != 0) {
			int candidato = m_indice_idioma_seleccionado;
			for (int i = 0; i < 2; i++) {
				candidato = (candidato + direccion + 2) % 2;
				if (EsSeleccionable(candidato)) {
					m_indice_idioma_seleccionado = candidato;
					break;
				}
			}
		}
		m_izquierda_presionada = izquierda_ahora;
		m_derecha_presionada = derecha_ahora;
		
		size_t pos_idioma = m_informacion[0].find("idioma_ingles=");
		m_informacion[0].replace(pos_idioma + 14, 1, to_string(m_indice_idioma_seleccionado));
		
		ofstream escritura("Opciones/Opciones.txt");
		if (!escritura.is_open()) {
			throw runtime_error("No se pudo abrir el archivo Opciones.txt");
		}
		for (int i = 0; i < m_informacion.size(); i++) {
			escritura<<m_informacion[i]<<endl;
		}
		escritura.close();
		
		m_texto_idioma.setString(m_opciones_idiomas[m_indice_idioma_seleccionado]);
		m_texto_idioma.setPosition(1150-m_texto_idioma.getLocalBounds().width/2.f,550.f + 2 * 100.f);
		break;
	}
	case 3: {
		if (cambio_de_escena) {
			juego.CambiarEscena(new EscenaMenuPrincipal);
			return;
		}
		break;
	}
	}
	ActualizarColoresOpciones();
}

void EscenaOpciones::Dibujar(RenderWindow &ventana) {
	DibujarFondoYPersonaje(ventana);
	ventana.draw(m_panel);
	DibujarTextoTituloYOpciones(ventana);
	ventana.draw(m_texto_idioma);
	ventana.draw(m_texto_volumen_musica);
	ventana.draw(m_texto_volumen_juego);
}
