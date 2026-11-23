#include "Pinche.h"
using namespace sf;
using namespace std;

Pinche::Pinche(char codigo, Vector2f pos):Trampa(ElegirImagen(codigo), pos) {}

bool Pinche::EsPinche(){
	return true;
}
