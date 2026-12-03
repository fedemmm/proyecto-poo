#ifndef OBJETOMURO_H
#define OBJETOMURO_H
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/System/Vector2.hpp>
#include "Objeto.h"
using namespace sf;
using namespace std;

class ObjetoMuro : public Objeto {
public:
	ObjetoMuro(string ruta, Vector2f m_pos);
	~ObjetoMuro();
};
#endif
