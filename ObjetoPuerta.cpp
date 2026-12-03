#include "ObjetoPuerta.h"

ObjetoPuerta::ObjetoPuerta(Vector2f posicion) : Objeto("Imagenes/Pruebas/puerta (1).png", posicion) {
	
}

bool ObjetoPuerta::EsPuerta(){
	return true;
}
