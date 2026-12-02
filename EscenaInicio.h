#ifndef ESCENAINICIO_H
#define ESCENAINICIO_H
#include "Escena.h"
using namespace sf;
using namespace std;

class EscenaInicio : public Escena {
public:
	EscenaInicio();
	void Actualizar(Juego &juego, float dt);
	void Dibujar(RenderWindow &ventana);
};

#endif

