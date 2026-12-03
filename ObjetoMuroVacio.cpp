#include "ObjetoMuroVacio.h"
using namespace sf;
using namespace std;

ObjetoMuroVacio::ObjetoMuroVacio(Vector2f pos) : ObjetoMuro("Imagenes/vacio.png", pos) {}
bool ObjetoMuroVacio::EsSolido() {
	return false;
}
