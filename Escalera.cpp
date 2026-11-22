#include "Escalera.h"
using namespace sf;
using namespace std;

Escalera::Escalera(Vector2f pos):Objeto("Imagenes/Textura escalera.png", pos) {}


bool Escalera::EsEscalera(){
	return true;
}
