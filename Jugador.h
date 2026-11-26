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

class Jugador: public Entidad {
private:
	int m_vida;
	float m_direccion=1.f;
	vector<Texture> m_correr;
	vector<Texture> m_ataque;
	vector<Texture> m_subir;
	Texture m_quieto;
	Texture m_muerto;
	
	Keyboard::Key Up= Keyboard::W;
	Keyboard::Key Right=Keyboard::D;
	Keyboard::Key Down=Keyboard::S;
	Keyboard::Key Left=Keyboard::A;
	Keyboard::Key Jump= Keyboard::Space;
	Keyboard::Key Attack= Keyboard::Right;
	
	bool m_escalando=false;
	float m_tiempo_invulnerable = 0.f;

public:
	Jugador(int vida, float x, float y, const CreaNiveles &crea_nivel);
	int ObtenerVida();
	void SumarVida(int vida);
	void Actualizar(float dt) override;//aca adentro va la logica de morir, quieto, etc
	void RecibirDanio();
	bool EstaVivo();
};

#endif
