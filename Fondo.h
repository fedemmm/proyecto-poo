#ifndef FONDO_H
#define FONDO_H
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <string>
using namespace sf;
using namespace std;

class Fondo {
public:
	Fondo(string nombre);
	void Dibujar(RenderWindow &w);
private:
	Texture t; Sprite s;
};

#endif

