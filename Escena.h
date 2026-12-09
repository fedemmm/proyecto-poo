#ifndef ESCENA_H
#define ESCENA_H
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Audio/SoundBuffer.hpp>
#include <SFML/Audio/Sound.hpp>
#include "Juego.h"
#include "Musica.h"
using namespace sf;
using namespace std;

class Juego;

class Escena {
public:
	Escena();
	virtual void Actualizar(Juego &juego, float dt) = 0;
	virtual void Dibujar(RenderWindow &ventana) = 0;
protected:
	void ConstructorFondoYPersonaje(string ruta_base_fondo, int cant_frames_fondo);
	void ActualizarFondoYPersonaje(float dt);
	void DibujarFondoYPersonaje(RenderWindow &ventana);
	void ConstructorTextoTituloYOpciones(vector<string> etiquetas);
	void DibujarTextoTituloYOpciones(RenderWindow &ventana);
	bool ActualizarSeleccionDeOpciones(bool vertical);
	void ConstructorPanel();
	void ActualizarMusica(Juego &juego, string ruta, float amplificador=1);
	virtual bool EsSeleccionable(int posible_indice);
	virtual void ActualizarColoresOpciones();
	
	// Fondo
	vector<Texture> m_frames_fondo;
	Sprite m_sprite_fondo;
	int m_frame_actual_fondo = 0;
	float m_tiempo_frame_fondo = 0.f;
	float m_duracion_frame_fondo = 0.15f;
	// Personaje
	vector<Texture> m_frames_personaje;
	Sprite m_sprite_personaje;
	int m_frame_actual_personaje = 0;
	float m_tiempo_frame_personaje = 0.f;
	float m_duracion_frame_personaje = 0.3f;
	// Panel
	RectangleShape m_panel;
	// Titulo
	Font m_fuente_titulo;
	Text m_titulo;
	// Opciones
	Font m_fuente_opciones;
	vector<string> m_etiquetas;
	vector<Text> m_opciones;
	int m_indice_seleccionado = 0;
	Keyboard::Key m_subir = Keyboard::W;
	Keyboard::Key m_bajar = Keyboard::S;
	Keyboard::Key m_izquierda = Keyboard::A;
	Keyboard::Key m_derecha = Keyboard::D;
	Keyboard::Key m_apretar = Keyboard::Return;
	bool m_subir_presionada;
	bool m_bajar_presionada;
	bool m_izquierda_presionada;
	bool m_derecha_presionada;
	bool m_apretar_presionada;
	// Musica
	bool m_musica_iniciada = false;
	int m_volumen_musica;
	int m_volumen_juego;
	// Idioma
	bool m_es_ingles;
};

#endif

