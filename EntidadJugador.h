#ifndef ENTIDADJUGADOR_H
#define ENTIDADJUGADOR_H
#include "Entidad.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Audio.hpp>
#include <vector>
using namespace std;
using namespace sf;

class EntidadJugador: public Entidad {
private:
	int m_vida;
	float m_direccion=1.f;
	vector<Texture> m_ataque;
	vector<Texture> m_subir;
	vector<Texture> m_aturdido;
	vector<Texture> m_quieto;
	vector<Texture> m_entrar;
	Texture m_muerto;
	Texture m_salto;
	
	Keyboard::Key Up= Keyboard::W;
	Keyboard::Key Right=Keyboard::D;
	Keyboard::Key Down=Keyboard::S;
	Keyboard::Key Left=Keyboard::A;
	Keyboard::Key Jump= Keyboard::Space;
	Keyboard::Key Attack= Keyboard::Left;
	Keyboard::Key Interact= Keyboard::E;
	
	
	bool m_escalando=false;
	float m_tiempo_invulnerable = 0.f;
	float m_tiempo_stun=0.f;
	int m_frame_stun=0;
	float m_duracion_frame_stun=0.2;
	
	bool m_inmovil=true;
	float m_tiempo_quieto=0.f;
	int m_frame_quieto=0;
	float m_duracion_frame_quieto=0.2;
	
	
	bool m_atacando=false;
	int m_frame_ataque = 0;//indice de que textura se usa de la animacion del ataque
	float m_tiempo_ataque = 0.f;//empieza desde 0 y cuenta hasta un valor que depende de duracion de frame y la cantidad de frames de la animacion
	float m_duracion_frame_ataque = 0.07;
	
	
	float m_tiempo_subir=0;
	int m_frame_subir=0;
	float m_duracion_frame_subir= 0.15;
	
	float m_tiempo_total_entrar=0.f;
	float m_tiempo_entrar=0;
	int m_frame_entrar=0;
	float m_duracion_frame_entrar= 0.2;
	bool m_entro_puerta = false;
	bool m_entrando = false;
	bool m_interact_anterior= false; // estado de la tecla en el frame pasado, para detectar el flanco
	
	SoundBuffer bufAtaque;
	Sound sonidoAtaque;
	SoundBuffer bufCorrer;
	Sound sonidoCorrer;
	bool corriendoAnterior = false;
	
public:
	EntidadJugador(int vida, float x, float y, const CreaNiveles &crea_nivel, float volumen_juego);
	int ObtenerVida();
	void SumarVida(int vida);
	void Actualizar(float dt) override;//aca adentro va la logica de morir, quieto, etc
	void RecibirDanio();
	bool EstaVivo();
	
	void IniciarAtaque();
	void ActualizarFrameAtaque(float dt);
	void TerminarAtaque();
	bool EstaAtacando();
	
	void ActualizarFrameMovimiento(float dt, bool corriendo);
	void ActualizarFrameEscalar(float dt,bool subiendo);//subiendo es true si esta subiendo o bajando, es diferente de m_escalando porque este solo dice si esta sobre una escalera
	
	void ActualizarFrameStun(float dt,bool aturdido);
	void ActualizarFrameQuieto(float dt,bool inmovil);
	
	bool EntrarPuerta(float dt);
	bool TerminoEntrarPuerta();
	
	FloatRect HitboxAtaque();
	
	void ActualizarSonidoCorrer(bool estaCorriendo);
};

#endif
