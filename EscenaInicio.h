#ifndef ESCENAINICIO_H
#define ESCENAINICIO_H
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <vector>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Window/Keyboard.hpp>
#include "Juego.h"
#include "Escena.h"
using namespace sf;
using namespace std;

class EscenaInicio : public Escena {
public:
	EscenaInicio();
	void Actualizar(Juego &juego, float dt);
	void Dibujar(RenderWindow &ventana);
private:
	// Fondo
	vector<Texture> m_frames;
	Sprite m_sprite_fondo;
	int m_frame_actual = 0;
	float m_tiempo_frame = 0.f;
	float m_duracion_frame = 0.08f;
	// Titulo
	Font m_fuente_titulo;
	Text m_titulo;
	// Comenzar
	Font m_fuente_opcion;
	Text m_opcion;
	// Seleccionar
	Keyboard::Key m_apretar = Keyboard::Return;
};

#endif

