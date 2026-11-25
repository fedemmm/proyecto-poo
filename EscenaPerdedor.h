#ifndef ESCENAPERDEDOR_H
#define ESCENAPERDEDOR_H
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Window/Keyboard.hpp>
#include "Escena.h"

using namespace sf;
using namespace std;

class EscenaPerdedor : public Escena {
public:
	EscenaPerdedor();
	void Actualizar(Juego &juego, float dt);
	void Dibujar(RenderWindow &ventana);
private:
	void CentrarEnPanel(Text &texto, float y);
	void ActualizarColoresOpciones();
	// Fondo
	Texture m_textura_fondo;
	Sprite m_sprite_fondo;
	// Personaje
	Texture m_textura_personaje;
	Sprite m_sprite_personaje;
	// Panel derecho
	Font m_fuente;
	RectangleShape m_panel;
	Text m_titulo;
	// Seleccion de opciones
	string m_etiquetas[2] = {"Reintentar", "Salir"};
	vector<Text> m_opciones;
	int m_indice_seleccionado = 0;
	float m_tiempo_de_navegacion = 0.15;
	Keyboard::Key m_subir = Keyboard::W;
	Keyboard::Key m_bajar = Keyboard::S;
	Keyboard::Key m_apretar = Keyboard::Return;
};

#endif

