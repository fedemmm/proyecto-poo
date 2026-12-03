#include "ObjetoMuroSolido.h"
using namespace sf;
using namespace std;

ObjetoMuroSolido::ObjetoMuroSolido(Vector2f pos) : ObjetoMuro("Imagenes/Muros/Textura muro gris.png", pos) {}
bool ObjetoMuroSolido::EsSolido() {
	return true;
}
