#include "Pinche.h"
using namespace sf;
using namespace std;

Pinche::Pinche(char codigo, Vector2f posicion):Trampa(ElegirImagen(codigo), posicion) {}

bool Pinche::EsPinche(){
	return true;
}
