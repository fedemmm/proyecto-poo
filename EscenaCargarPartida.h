#ifndef ESCENACARGARPARTIDA_H
#define ESCENACARGARPARTIDA_H
#include "Escena.h"
using namespace sf;
using namespace std;

class EscenaCargarPartida : public Escena {
public:
	EscenaCargarPartida();
	void Actualizar(Juego &juego, float dt) override;
	void Dibujar(RenderWindow &ventana) override;
private:
	// Informacion
	vector<Text> m_informacion;
};
#endif
