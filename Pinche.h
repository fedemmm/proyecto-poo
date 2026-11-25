#ifndef PINCHE_H
#define PINCHE_H
#include "Trampa.h"
using namespace sf;
using namespace std;

class Pinche : public Trampa {
public:
	Pinche(char codigo, Vector2f posicion={0,0});
	bool EsPinche() override;
private:
	static string ElegirImagen(char codigo) {
		switch (codigo) {
		case '^': return "Imagenes/Pinche/Textura pincho 3 puntas abajo.png";
		case 'v': return "Imagenes/Pinche/Textura pincho 3 puntas arriba.png";
		case '<': return "Imagenes/Pinche/Textura pincho 3 puntas derecha.png";
		case '>': return "Imagenes/Pinche/Textura pincho 3 puntas izquierda.png";
		}
	}
};

#endif

