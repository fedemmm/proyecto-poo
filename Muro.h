#ifndef MURO_H
#define MURO_H
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/System/Vector2.hpp>
#include "Objeto.h"
using namespace sf;
using namespace std;

class Muro : public Objeto {
public:
	Muro(string ruta, Vector2f m_pos);
	~Muro();
	bool virtual EsSolido()=0;
};
#endif
