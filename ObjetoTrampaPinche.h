#ifndef OBJETOTRAMPAPINCHE_H
#define OBJETOTRAMPAPINCHE_H
#include "ObjetoTrampa.h"
using namespace sf;
using namespace std;

class ObjetoTrampaPinche : public ObjetoTrampa {
public:
	ObjetoTrampaPinche(char codigo, Vector2f posicion={0,0});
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

