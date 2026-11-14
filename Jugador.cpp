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
	
	
}
