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
	Keyboard::Key Up,Right,Down, Left, Attack,Jump;
public:
	Jugador(int v,float x,float y);
	int GetVida();
	void ModVida(int v);
	void Actualizar(float dt)override;//aca adentro va la logica de morir, quieto, etc
};

#endif
