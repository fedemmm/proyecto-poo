#include "ObjetoTrampaPinche.h"
using namespace sf;
using namespace std;

ObjetoTrampaPinche::ObjetoTrampaPinche(char codigo, Vector2f posicion) : ObjetoTrampa(ElegirImagen(codigo), posicion) {}

bool ObjetoTrampaPinche::EsPinche(){
	return true;
}
