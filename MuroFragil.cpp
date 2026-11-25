#include "MuroFragil.h"
using namespace sf;
using namespace std;

MuroFragil::MuroFragil(Vector2f pos):Muro("Imagenes/Muros/Textura muro fragil gris.png", pos) {}
bool MuroFragil::EsSolido() {
	return true;
}
