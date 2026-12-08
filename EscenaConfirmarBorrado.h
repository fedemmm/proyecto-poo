#ifndef ESCENACONFIRMARBORRADO_H
#define ESCENACONFIRMARBORRADO_H
#include "Escena.h"
using namespace sf;
using namespace std;

class EscenaConfirmarBorrado : public Escena {
public:
	EscenaConfirmarBorrado(int partida);
	void Actualizar(Juego &juego, float dt) override;
	void Dibujar(RenderWindow &ventana) override;
private:
	int m_partida;
	Text m_mensaje;
};

#endif

