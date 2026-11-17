#ifndef CREANIVELES_H
#define CREANIVELES_H
#include <SFML/Graphics/RenderWindow.hpp>
#include "matrix"
#include "Objeto.h"
using namespace sf;
using namespace std;

class CreaNiveles {
public:
	CreaNiveles();
	~CreaNiveles();
	Objeto* CrearObjeto(char c);
	void ColocarObjeto(int i, int j, Objeto* m);
	void CargarNivel(int num);
	void Actualizar();
	void Dibujar(RenderWindow &w);
private:
	matrix<Objeto*> elementos;
};

#endif
