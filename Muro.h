#ifndef MURO_H
#define MURO_H
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/System/Vector2.hpp>
using namespace sf;
using namespace std;

class Muro {
public:
	Muro(string ruta, Vector2f m_pos);
	virtual ~Muro();
	Muro(const Muro& otro);
	Muro& operator=(const Muro& otro);
	void virtual Actualizar();
	bool virtual EsSolido()=0;
	void Dibujar(RenderWindow &w);
	float LongLado();
	void ModifPos(Vector2f pos);
private:
	Texture t; Sprite s; float m_lado; Vector2f m_pos;
};
#endif
