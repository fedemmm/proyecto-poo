#ifndef ESCENAINICIO_H
#define ESCENAINICIO_H
#include "Escena.h"
using namespace sf;
using namespace std;

class EscenaInicio : public Escena {
public:
	EscenaInicio(bool es_ingles);
	void Actualizar(Juego &juego, float dt);
	void Dibujar(RenderWindow &ventana);
private:
	bool m_es_ingles;
};

#endif

