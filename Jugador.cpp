#include "Jugador.h"

using namespace std;
using namespace sf;

Jugador::Jugador(int v,float x,float y):Entidad(x,y){
	vida=v;
	quieto.loadFromFile("Imagenes/Caballero.png");
	spr.setTexture(quieto);
}
int Jugador::GetVida(){
	return vida;
}
void Jugador::ModVida(int v){
	vida=v;
}
void Jugador::Actualizar(float dt){
	
	
	const float Vel_Max = 300.f;     // px/s, velocidad máxima de correr
	const float Aceleracion = 1000.f; // px/s², cuánto gana velocidad por segundo
	const float Gravedad = 1200.f;    // px/s², tirón hacia abajo
	const float VelCaidaMax = 800.f;  // px/s, velocidad máxima de caída
	const float VelSalto = -500.f;    // px/s, negativo = hacia arriba
	const float Piso = 500.f;         // posición y del suelo (provisoria)
	
	
	float dir = 0.f;
	if(Keyboard::isKeyPressed(Right)) dir += 1.f;
	if(Keyboard::isKeyPressed(Left))  dir -= 1.f;
	
	if(dir != 0.f){
		// acelera hacia la dirección pulsada, sin pasar la máxima
		vel.x += dir * Aceleracion * dt;
		if(vel.x >  Vel_Max) vel.x =  Vel_Max;
		if(vel.x < -Vel_Max) vel.x = -Vel_Max;
	}else{
		// sin tecla: frena hasta detenerse
		vel.x = 0.f;
	}
	spr.move(vel.x * dt, 0.f);
	
	
}
	
