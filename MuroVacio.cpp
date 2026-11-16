#include "MuroVacio.h"
using namespace sf;
using namespace std;

MuroVacio::MuroVacio(Vector2f pos):Muro("Imagenes/vacio.png", pos) {}
bool MuroVacio::EsSolido() {
	return false;
}
