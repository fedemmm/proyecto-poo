#include "Fondo.h"
#include <SFML/Graphics/RenderWindow.hpp>
using namespace sf;
using namespace std;

Fondo::Fondo(string nombre) {
	t.loadFromFile(nombre);
	s.setTexture(t);
	s.setPosition(0,0);
	s.setScale(1.39535,1.40625);
}
void Fondo::Dibujar(RenderWindow &w) {
	w.draw(s);
}
