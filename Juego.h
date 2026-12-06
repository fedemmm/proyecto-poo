#ifndef JUEGO_H
#define JUEGO_H
#include <SFML/Graphics/RenderWindow.hpp>
#include "Musica.h"
using namespace sf;
using namespace std;

class Escena;

class Juego {
public:
	Juego(Escena *escena);
	~Juego();
	void Jugar();
	void CambiarEscena(Escena *nueva_escena);
	Musica& ObtenerMusica();
private:
	RenderWindow m_ventana;
	Escena *m_escena;
	Escena *m_proximo = nullptr;
	Musica m_musica;
};

#endif

