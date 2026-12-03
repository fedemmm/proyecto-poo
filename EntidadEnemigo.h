#ifndef ENTIDADENEMIGO_H
#define ENTIDADENEMIGO_H
#include "Entidad.h"
#include "Hitbox.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <vector>

using namespace std;
using namespace sf;

class EntidadEnemigo : public Entidad {
	
private:
	bool m_vivo=true;	
	
public:
	EntidadEnemigo(float x,float y,const CreaNiveles &crea_nivel);
	virtual ~EntidadEnemigo(){}
	void Actualizar(float dt) override;
	int VerDireccion();
	void Morir();
	bool EstaVivo();
	
	bool HayMuroAdelante() const;
	bool HayPisoAdelante() const;
};


#endif
