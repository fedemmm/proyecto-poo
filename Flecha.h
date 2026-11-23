#ifndef FLECHA_H
#define FLECHA_H
#include "Entidad.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
using namespace std;
using namespace sf;


class Flecha : public Entidad{
private:
	Texture m_textura;
	float m_direccion;
	bool m_activa=true;
	const float velocidad=500.f;
public:
	Flecha(float x, float y, float direccion, const CreaNiveles &crea_nivel);
	void Actualizar(float dt) override;
	bool Activa();
	void Desactivar();
};
#endif
