#include "ObjetoEscalera.h"
using namespace sf;
using namespace std;

ObjetoEscalera::ObjetoEscalera(Vector2f pos):Objeto("Imagenes/Textura escalera.png", pos) {}


bool ObjetoEscalera::EsEscalera(){
	return true;
}
