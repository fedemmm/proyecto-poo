#ifndef ESCENAMENUSECUNDARIO_H
#define ESCENAMENUSECUNDARIO_H
#include "Escena.h"
using namespace sf;
using namespace std;

class EscenaMenuSecundario : public Escena {
public:
	EscenaMenuSecundario(int partida);
	void Actualizar(Juego &juego, float dt) override;
	void Dibujar(RenderWindow &ventana) override;
private:
	int m_partida;
};

#endif

