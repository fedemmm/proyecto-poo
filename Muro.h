#ifndef MURO_H
#define MURO_H
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
using namespace sf;
using namespace std;

class Muro {
public:
	Muro(string ruta, float escala, int posx, int posy);
	virtual ~Muro();
	void virtual Actualizar();
	void Dibujar(RenderWindow &w);
	int LongLado();
	void ModifPos(int x, int y);
private:
	Texture t; Sprite s; int m_lado; int m_posx, m_posy;
};
#endif
