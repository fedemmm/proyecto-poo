#ifndef JUGADOR_H
#define JUGADOR_H
#include "Entidad.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <vector>
using namespace std;
using namespace sf;

class Jugador: public Entidad{
private:
	int vida;
	vector<Texture> correr;
	vector<Texture> ataque;
	vector<Texture> subir;
	Texture quieto;
	Texture muerto;
	
	Keyboard::Key Up= Keyboard::W;
	Keyboard::Key Right=Keyboard::D;
	Keyboard::Key Down=Keyboard::S;
	Keyboard::Key Left=Keyboard::A;
	Keyboard::Key Jump= Keyboard::Space;
	Keyboard::Key Attack= Keyboard::Right;
public:
	Jugador(int v,float x,float y);
	int GetVida();
	void ModVida(int v);
	void Actualizar(float dt, CreaNiveles &nivel) override;//aca adentro va la logica de morir, quieto, etc
};

#endif
