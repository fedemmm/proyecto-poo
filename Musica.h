#ifndef MUSICA_H
#define MUSICA_H
#include <SFML/Audio/Music.hpp>
using namespace sf;
using namespace std;

class Musica {
public:
	void Reproducir(string ruta, float volumen);
	string ObtenerPistaActual();
	void CambiarVolumen(float volumen);
	float ObtenerVolumen();
private:
	Music m_cancion;
	string m_pista_actual;
};

#endif

