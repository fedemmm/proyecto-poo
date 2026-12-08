#include "Musica.h"
using namespace sf;
using namespace std;

void Musica::Reproducir(string ruta, float volumen) {
	m_cancion.openFromFile(ruta);
	m_cancion.setLoop(true);
	m_cancion.setVolume(volumen);
	m_cancion.play();
	m_pista_actual = ruta;
}

string Musica::ObtenerPistaActual() {
	return m_pista_actual;
}

void Musica::CambiarVolumen(float volumen) {
	m_cancion.setVolume(volumen);
}

float Musica::ObtenerVolumen() {
	return m_cancion.getVolume();
}
