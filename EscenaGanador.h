#ifndef ESCENAGANADOR_H
#define ESCENAGANADOR_H
#include <SFML/Graphics/CircleShape.hpp>
#include "Escena.h"
using namespace sf;
using namespace std;

class EscenaGanador : public Escena {
public:
	EscenaGanador(int partida, int nivel, int monedas, float tiempo);
	void Actualizar(Juego &juego, float dt) override;
	void Dibujar(RenderWindow &ventana) override;
private:
	int m_partida;
	int m_nivel;
	void CentrarEnPanel(Text &texto, float y);
	// Fondo
	Texture m_textura_fondo_ganador;
	Sprite m_sprite_fondo_ganador;
	float m_desplazamiento = 0.f;
	float m_velocidad_fondo = 250.f;
	// Personaje
	vector<Texture> m_frames_personaje_ganador;
	Sprite m_sprite_personaje_ganador;
	int m_frame_actual_personaje_ganador = 0;
	float m_tiempo_frame_personaje_ganador = 0.f;
	float m_duracion_frame_personaje_ganador = 0.25f;
	// Panel derecho
	RectangleShape m_panel;
	Text m_mensaje_ganador;
	Text m_texto_monedas;
	Text m_texto_tiempo;
	vector<CircleShape> m_iconos_moneda;
	// Sonido
	SoundBuffer m_buf_victoria;
	Sound m_sonido_victoria;
};
#endif
