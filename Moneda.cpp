#include "Moneda.h"
using namespace sf;
using namespace std;

Moneda::Moneda(Vector2f pos) : Objeto("Imagenes/Textura moneda.png", pos) {}

bool Moneda::EsMoneda(){
	return true;
}
