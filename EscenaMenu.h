#ifndef ESCENAMENU_H
#define ESCENAMENU_H
#include <SFML/Graphics/RenderWindow.hpp>
#include <vector>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include "Juego.h"
#include "Escena.h"
using namespace sf;
using namespace std;

class EscenaMenu : public Escena {
public:
	EscenaMenu();
	void Actualizar(Juego &juego, float dt);
	void Dibujar(RenderWindow &ventana);
private:
	void ActualizarColoresOpciones();
	// Fondo
	vector<Texture> m_frames;
	Sprite m_sprite_fondo;
	int m_frame_actual = 0;
	float m_tiempo_frame = 0.f;
	float m_duracion_frame = 0.08f;
	// Titulo
	Font m_fuente_titulo;
	Text m_titulo;
	// Seleccion de opciones
	Font m_fuente_opciones;
	string m_etiquetas[3] = {"Nueva partida", "Cargar partida", "Salir"};
	vector<Text> m_opciones;
	int m_indice_seleccionado = 0;
	float m_tiempo_de_navegacion = 0.3;
	Keyboard::Key m_subir = Keyboard::W;
	Keyboard::Key m_bajar = Keyboard::S;
	Keyboard::Key m_apretar = Keyboard::Return;
	// Panel
	RectangleShape m_panel;
};

#endif

