#ifndef ESCENAGANADOR_H
#define ESCENAGANADOR_H
#include <SFML/Graphics.hpp>
#include <vector>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Keyboard.hpp>
#include "Escena.h"
using namespace sf;
using namespace std;

class EscenaGanador : public Escena {
public:
	EscenaGanador(float tiempo, int monedas);

	void Actualizar(Juego &juego, float dt);
	void Dibujar(RenderWindow &ventana);
	
private:
	void CentrarEnPanel(Text &texto, float y);
	void ActualizarTextoMonedasYTiempo();
	void ActualizarColoresOpciones();
	// Fondo
	Texture m_textura_fondo;
	Sprite m_sprite_fondo;
	float m_desplazamiento = 0.f;
	float m_velocidad_fondo = 250.f;
	// Personaje
	vector<Texture> m_frames;
	Sprite m_sprite_personaje;
	int m_frame_actual = 0;
	float m_tiempo_frame = 0.f;
	float m_duracion_frame = 0.25f;
	// Panel derecho
	Font m_fuente;
	RectangleShape m_panel;
	Text m_titulo;
	Text m_texto_monedas;
	Text m_texto_tiempo;
	vector<CircleShape> m_iconos_moneda;
	int m_monedas = 0;
	float m_tiempo  = 0.f;
	// Seleccion de opciones
	string m_etiquetas[3] = {"Volver a jugar", "Continuar", "Salir"};
	vector<Text> m_opciones;
	int m_indice_seleccionado = 0;
	float m_tiempo_de_navegacion = 0.15;
	Keyboard::Key m_subir = Keyboard::W;
	Keyboard::Key m_bajar = Keyboard::S;
	Keyboard::Key m_apretar = Keyboard::Return;
};
#endif
