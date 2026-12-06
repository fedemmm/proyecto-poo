#include "ObjetoPuerta.h"

ObjetoPuerta::ObjetoPuerta(Vector2f posicion) : Objeto("Imagenes/Puertas/puerta_cerrada.png", posicion) {
	
}

bool ObjetoPuerta::EsPuerta(){
	return true;
}
