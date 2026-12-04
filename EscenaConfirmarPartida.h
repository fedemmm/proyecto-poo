#ifndef ESCENACONFIRMARPARTIDA_H
#define ESCENACONFIRMARPARTIDA_H
#include "Escena.h"
using namespace sf;
using namespace std;

class EscenaConfirmarPartida : public Escena {
public:
	EscenaConfirmarPartida(bool es_ingles, int partida);
	void Actualizar(Juego &juego, float dt) override;
	void Dibujar(RenderWindow &ventana) override;
private:
	bool m_es_ingles;
	int m_partida;
	Text m_mensaje;
};

#endif

