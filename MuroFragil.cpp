#include "MuroFragil.h"
using namespace sf;
using namespace std;

MuroFragil::MuroFragil(Vector2f pos):Muro("Imagenes/Textura muro fragil.png", pos) {}
bool MuroFragil::EsSolido() {
	return true;
}
