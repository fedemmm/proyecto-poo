#include "Puerta.h"

Puerta::Puerta(Vector2f posicion):Objeto("Imagenes/Pruebas/puerta (1).png", posicion) {
	
}

bool Puerta::EsPuerta(){
	return true;
}
