#ifndef CREAMUROS_H
#define CREAMUROS_H
#include <SFML/Graphics/RenderWindow.hpp>
#include <vector>
#include "Muro.h"
using namespace sf;
using namespace std;

class CreaMuros {
public:
	CreaMuros();
	~CreaMuros();
	void Actualizar();
	void Dibujar(RenderWindow &w);
private:
	vector<Muro*> muritos;
};

#endif
