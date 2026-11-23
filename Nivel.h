#ifndef NIVEL_H
#define NIVEL_H
#include <SFML/Graphics/RenderWindow.hpp>
#include "Escena.h"
#include "Fondo.h"
#include "Jugador.h"
#include "CreaNiveles.h"
using namespace sf;
using namespace std;

class Nivel : public Escena {
public:
	Nivel(int nivel);
	virtual void Actualizar(Juego &juego, float dt) override;
	virtual void Dibujar(RenderWindow &ventana) override;
	void VerificarDanio();
	
private:
	Fondo m_fondo;
	CreaNiveles m_crea_niveles;
	Jugador m_jugador;
	static CreaNiveles& CargarYDevolver(CreaNiveles& crea_nivel, int nivel) {
		crea_nivel.CargarNivel(nivel);
		return crea_nivel;
	}
};

#endif

