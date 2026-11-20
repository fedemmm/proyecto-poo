#include "Jugador.h"
#include <iostream>
using namespace std;
using namespace sf;

Jugador::Jugador(int v,float x,float y):Entidad(x,y,Hitbox(40.f, 55.f, Vector2f(-8.f, -10.f))){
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

void Jugador::Actualizar(float dt, CreaNiveles &nivel) {
	const float Vel_Max = 300.f;
	const float Aceleracion = 1000.f;
	const float Gravedad = 1200.f;
	const float VelCaidaMax = 5000.f;
	const float VelSalto = -400.f;
	
	
	// 1. ¿Está apoyado? Se consulta antes de mover nada
	bool enSuelo = EnSuelo(nivel);
	
	// 2. Horizontal (igual que antes)
	float dir = 0.f;
	if (Keyboard::isKeyPressed(Right)) dir += 1.f;
	if (Keyboard::isKeyPressed(Left))  dir -= 1.f;
	
	if (dir != 0.f) {
		vel.x += dir * Aceleracion * dt;
		if (vel.x >  Vel_Max) vel.x =  Vel_Max;
		if (vel.x < -Vel_Max) vel.x = -Vel_Max;
	} else {
		vel.x = 0.f;
	}
	
	// 3. Vertical: salto o gravedad
	if (enSuelo) {
		if (vel.y > 0.f) vel.y = 0.f;          // apoyado: no acumular caída
		if (Keyboard::isKeyPressed(Jump)) vel.y = VelSalto;
	} else {
		vel.y += Gravedad * dt;
		if (vel.y > VelCaidaMax) vel.y = VelCaidaMax;
	}

	// 4. Mover eje por eje
	MoverEje(vel.x * dt, 0.f, nivel);
	MoverEje(0.f, vel.y * dt, nivel);
}
