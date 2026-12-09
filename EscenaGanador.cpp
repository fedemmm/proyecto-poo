#include "EscenaGanador.h"
#include <cmath>
#include <iomanip>
#include <sstream>
#include <iostream>
#include <SFML/System/Vector2.hpp>
#include <SFML/System/Sleep.hpp>
#include <fstream>
#include "EscenaNivel.h"
#include "EscenaCargarNivel.h"
using namespace sf;
using namespace std;

EscenaGanador::EscenaGanador(int partida, int nivel, int monedas, float tiempo) : m_partida(partida), m_nivel(nivel) {
	// Constructores
	vector<string> etiquetas;
	if (m_es_ingles) {
		etiquetas.push_back("Play again");
		etiquetas.push_back("Next level");
		etiquetas.push_back("Exit");
	} else {
		etiquetas.push_back("Volver a jugar");
		etiquetas.push_back("Siguiente nivel");
		etiquetas.push_back("Salir");
	}
	ConstructorTextoTituloYOpciones(etiquetas);
	//Carga de fondo
	m_textura_fondo_ganador.loadFromFile("Imagenes/Textura fondo escena ganador v2.png");
	m_textura_fondo_ganador.setRepeated(true);
	m_sprite_fondo_ganador.setTexture(m_textura_fondo_ganador);
	m_sprite_fondo_ganador.setPosition(0.f, -250.f);
	//Carga de personaje
	for (size_t i=0; i<4; i++) {
		stringstream ruta;
		ruta<<"Imagenes/Personaje/Caminar/camina_der_"<<i+1<<".png";
		Texture textura_personaje;
		textura_personaje.loadFromFile(ruta.str());
		m_frames_personaje_ganador.push_back(textura_personaje);
	}
	m_sprite_personaje_ganador.setTexture(m_frames_personaje_ganador[0]);
	m_sprite_personaje_ganador.setPosition(350,662);
	m_sprite_personaje_ganador.setScale(6,6);
	// Mensaje
	m_mensaje_ganador.setFont(m_fuente_opciones);
	if (m_es_ingles) {
		m_mensaje_ganador.setString("Level cleared");
	} else {
		m_mensaje_ganador.setString("Nivel superado");
	}
	m_mensaje_ganador.setCharacterSize(48);
	m_mensaje_ganador.setFillColor(Color::White);
	m_mensaje_ganador.setOutlineColor(Color::Black);
	m_mensaje_ganador.setOutlineThickness(3);
	// Panel
	float ancho_panel = m_mensaje_ganador.getLocalBounds().width + 80;
	m_panel.setSize(Vector2f(ancho_panel, 800));
	m_panel.setPosition(1100, 150);
	m_panel.setFillColor(Color(20, 20, 30, 230));
	m_panel.setOutlineColor(Color::Black);
	m_panel.setOutlineThickness(10);
	
	CentrarEnPanel(m_mensaje_ganador, 250);
	// Texto monedas
	m_texto_monedas.setFont(m_fuente_opciones);
	m_texto_monedas.setCharacterSize(24);
	m_texto_monedas.setFillColor(Color::White);
	m_texto_monedas.setOutlineColor(Color::Black);
	m_texto_monedas.setOutlineThickness(2);
	// Texto tiempo
	m_texto_tiempo.setFont(m_fuente_opciones);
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
		moneda.setPosition(centro_x + (i - 1) * separacion, 515);
		moneda.setOutlineThickness(2);
		m_iconos_moneda.push_back(moneda);
	}
	// Color de cada moneda: dorada si se consiguió, gris si no
	for (int i = 0; i < 3; ++i) {
		if (i < monedas) {
			m_iconos_moneda[i].setFillColor(Color(255, 200, 40));
			m_iconos_moneda[i].setOutlineColor(Color(150, 100, 0));
		} else {
			m_iconos_moneda[i].setFillColor(Color(60, 60, 60));
			m_iconos_moneda[i].setOutlineColor(Color(100, 100, 100));
		}
	}
	if (m_es_ingles) {
		m_texto_monedas.setString("Coins: " + to_string(monedas) + " / 3");
	} else {
		m_texto_monedas.setString("Monedas: " + to_string(monedas) + " / 3");
	}
	CentrarEnPanel(m_texto_monedas, 430);
	// Formato mm:ss.cc
	int minutos = tiempo / 60;
	float segs  = fmod(tiempo, 60.f);
	stringstream mensaje_tiempo;
	if (m_es_ingles) {
		mensaje_tiempo<<"Time: "<<setfill('0')<<setw(2)<<minutos<<":"<<setw(5)<<fixed<<setprecision(2)<<segs;
	} else {
		mensaje_tiempo<<"Tiempo: "<<setfill('0')<<setw(2)<<minutos<<":"<<setw(5)<<fixed<<setprecision(2)<<segs;
	}
	m_texto_tiempo.setString(mensaje_tiempo.str());
	CentrarEnPanel(m_texto_tiempo, 350);
	for (size_t i = 0; i < m_opciones.size(); i++) {
		m_opciones[i].setCharacterSize(24);
		m_opciones[i].setOutlineThickness(2);
		CentrarEnPanel(m_opciones[i], 650.f + i * 80.f);
	}
	ActualizarColoresOpciones();
	// Lectura de datos de la partida
	stringstream ruta;
	ruta<<"Partidas/Partida "<<partida<<".txt";
	vector<string> informacion;
	string linea;
	ifstream lectura(ruta.str());
	if (!lectura.is_open()) {
		throw runtime_error("No se pudo abrir el archivo " + ruta.str());
	}
	while(getline(lectura, linea)) {
		informacion.push_back(linea);
	}
	lectura.close();
	// Actualizacion de datos de la partida
	size_t pos_completado = informacion[nivel-1].find("completado=");
	informacion[nivel-1].replace(pos_completado + 11, 1, "1");
	size_t pos_monedas = informacion[nivel-1].find("monedas=");
	size_t pos_tiempo = informacion[nivel-1].find("tiempo=");
	int tiempo_previo = stoi(informacion[nivel-1].substr(pos_tiempo + 7));
	if (informacion[nivel-1][pos_monedas + 8] - '0' < monedas) {
		informacion[nivel-1].replace(pos_monedas + 8, 1, to_string(monedas));
		informacion[nivel-1].erase(pos_tiempo + 7);
		informacion[nivel-1].insert(pos_tiempo + 7, to_string(tiempo));
	} else if (informacion[nivel-1][pos_monedas + 8] - '0' == monedas and tiempo_previo < tiempo) {
		informacion[nivel-1].erase(pos_tiempo + 7);
		informacion[nivel-1].insert(pos_tiempo + 7, to_string(tiempo));
	}
	// Reescritura en el archivo partida
	ofstream escritura(ruta.str());
	if (!escritura.is_open()) {
		throw runtime_error("No se pudo abrir el archivo " + ruta.str());
	}
	for(size_t i=0; i<informacion.size(); i++) {
		escritura<<informacion[i]<<endl;
	}
	escritura.close();
	// Sonido
	m_buf_victoria.loadFromFile("Audio/Escenas/Sonido de victoria.ogg");
	m_sonido_victoria.setBuffer(m_buf_victoria);
	m_sonido_victoria.setVolume(m_volumen_musica);
	m_sonido_victoria.play();
}

void EscenaGanador::Actualizar(Juego &juego, float dt) {
	// Musica
	ActualizarMusica(juego, "Audio/Escenas/Cancion de victoria.ogg", 0.7);
	
	// Fondo: avanza y se envuelve con fmod
	float ancho_textura = m_textura_fondo_ganador.getSize().x;
	m_desplazamiento = fmod(m_desplazamiento + m_velocidad_fondo * dt, ancho_textura);
	m_sprite_fondo_ganador.setTextureRect(IntRect(m_desplazamiento, 0, m_textura_fondo_ganador.getSize().x, m_textura_fondo_ganador.getSize().y));
	// Personaje: cambia de frame en bucle
	m_tiempo_frame_personaje_ganador += dt;
	if (m_tiempo_frame_personaje_ganador >= m_duracion_frame_personaje_ganador) {
		m_tiempo_frame_personaje_ganador -= m_duracion_frame_personaje_ganador;
		m_frame_actual_personaje_ganador = (m_frame_actual_personaje_ganador + 1)%m_frames_personaje_ganador.size();
		m_sprite_personaje_ganador.setTexture(m_frames_personaje_ganador[m_frame_actual_personaje_ganador]);
	}
	bool cambio_de_escena = ActualizarSeleccionDeOpciones(true);
	if (cambio_de_escena) {
		switch (m_indice_seleccionado) {
		case 0:
			juego.CambiarEscena(new EscenaNivel(m_partida, m_nivel));
			return;
		case 1:
			juego.CambiarEscena(new EscenaNivel(m_partida, m_nivel + 1));
			return;
		case 2:
			juego.CambiarEscena(new EscenaCargarNivel(m_partida));
			return;
		}
	}
	ActualizarColoresOpciones();
}

void EscenaGanador::Dibujar(RenderWindow &ventana) {
	ventana.draw(m_sprite_fondo_ganador);
	ventana.draw(m_sprite_personaje_ganador);
	ventana.draw(m_panel);
	ventana.draw(m_mensaje_ganador);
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
