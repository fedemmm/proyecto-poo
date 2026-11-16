#ifndef CREAMUROS_H
#define CREAMUROS_H
#include <SFML/Graphics/RenderWindow.hpp>
#include "matrix"
#include "Muro.h"
using namespace sf;
using namespace std;

class CreaMuros {
public:
	CreaMuros();
	~CreaMuros();
	Muro* CrearMuro(char c);
	void ColocarMuro(int i, int j, Muro* m);
	void CargarNivel(int num);
	void Actualizar();
	void Dibujar(RenderWindow &w);
private:
	matrix<Muro*> muritos;
};

#endif
