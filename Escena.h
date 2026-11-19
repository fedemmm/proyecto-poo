#ifndef ESCENA_H
#define ESCENA_H
#include <SFML/Graphics/RenderWindow.hpp>
using namespace sf;
using namespace std;

class Juego;

class Escena {
public:
	virtual void Actualizar(Juego &juego, float dt=0) = 0;
	virtual void Dibujar(RenderWindow &m_ventana) = 0;
};

#endif

