#include "ObjetoMoneda.h"
using namespace sf;
using namespace std;

ObjetoMoneda::ObjetoMoneda(Vector2f pos) : Objeto("Imagenes/moneda.png", pos) {}

bool ObjetoMoneda::EsMoneda(){
	return true;
}
