#ifndef ENTIDADFLECHA_H
#define ENTIDADFLECHA_H
#include "Entidad.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
using namespace std;
using namespace sf;


class EntidadFlecha : public Entidad {
private:
	Texture m_textura;
	float m_direccion;
	bool m_activa=true;
	const float velocidad=500.f;
public:
	EntidadFlecha(float x, float y, float direccion, const CreaNiveles &crea_nivel);
	void Actualizar(float dt) override;
	bool Activa();
	void Desactivar();
};
#endif
