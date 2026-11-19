#ifndef NIVEL_H
#define NIVEL_H
#include <SFML/Graphics/RenderWindow.hpp>
#include "Escena.h"
#include "Fondo.h"
#include "Jugador.h"
#include "CreaNiveles.h"
using namespace sf;
using namespace std;

class Nivel : public Escena {
public:
	Nivel(int nivel);
	virtual void Actualizar(Juego &juego, float dt) override;
	virtual void Dibujar(RenderWindow &ventana) override;
private:
	Fondo m_fondo;
	Jugador m_jugador;
	CreaNiveles m_crea_niveles;
};

#endif

