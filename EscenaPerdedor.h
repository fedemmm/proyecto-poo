#ifndef ESCENAPERDEDOR_H
#define ESCENAPERDEDOR_H
#include "Escena.h"
using namespace sf;
using namespace std;

class EscenaPerdedor : public Escena {
public:
	EscenaPerdedor(int partida, int nivel);
	void Actualizar(Juego &juego, float dt) override;
	void Dibujar(RenderWindow &ventana) override;
private:
	int m_partida;
	int m_nivel;
	
	void CentrarEnPanel(Text &texto, float y);
	// Fondo
	Texture m_textura_fondo_perdedor;
	Sprite m_sprite_fondo_perdedor;
	// Personaje
	Texture m_textura_personaje_perdedor;
	Sprite m_sprite_personaje_perdedor;
	// Panel derecho
	RectangleShape m_panel;
	Text m_mensaje_perdedor;
	// Sonido
	SoundBuffer m_buf_derrota;
	Sound m_sonido_derrota;
};

#endif

