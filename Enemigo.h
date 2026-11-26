#ifndef ENEMIGO_H
#define ENEMIGO_H

#include "Entidad.h"
#include "Hitbox.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <vector>

using namespace std;
using namespace sf;

class Enemigo : public Entidad{
	
private:
	vector<Texture> m_mover;
	Texture m_muerto;
	int m_direccion=1; //1 derecha, -1 izquierda
	bool m_vivo=true;	
	
public:
	Enemigo(float x,float y,const CreaNiveles &crea_nivel);
	virtual ~Enemigo(){}
	void Actualizar(float dt) override;
	int VerDireccion();
	void Morir();
	bool EstaVivo();
	
	bool HayMuroAdelante() const;
	bool HayPisoAdelante() const;
};


#endif
