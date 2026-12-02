#ifndef CREANIVELES_H
#define CREANIVELES_H
#include <SFML/Graphics/RenderWindow.hpp>
#include "matrix"
#include "Objeto.h"
using namespace sf;
using namespace std;

const float tamanio = 60.f; //sirve para el metodo colisiona

class CreaNiveles {
public:
	CreaNiveles();
	~CreaNiveles();
	Objeto* CrearObjeto(char c);
	void ColocarObjeto(int i, int j, Objeto* m);
	void CargarNivel(int num);
	void Actualizar();
	void Dibujar(RenderWindow &w);
	matrix<Objeto*> ObtenerMapa() const;
	
	Objeto* ObtenerObjeto(int i, int j);
	void VaciarCelda(int i, int j);
	
private:
	matrix<Objeto*> elementos;
};

#endif
