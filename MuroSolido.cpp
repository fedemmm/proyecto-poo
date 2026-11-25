#include "MuroSolido.h"
using namespace sf;
using namespace std;

MuroSolido::MuroSolido(Vector2f pos):Muro("Imagenes/Muros/Textura muro gris.png", pos) {}
bool MuroSolido::EsSolido() {
	return true;
}
