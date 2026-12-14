#ifndef CREANIVELES_H
#define CREANIVELES_H
#include <SFML/Graphics/RenderWindow.hpp>
#include <fstream>
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>
#include "matrix"
#include "Objeto.h"
#include "ObjetoMuroSolido.h"
#include "ObjetoMuroFragil.h"
#include "ObjetoMuroVacio.h"
#include "ObjetoMuro.h"
#include "ObjetoEscalera.h"
#include "ObjetoTrampaPinche.h"
#include "ObjetoMoneda.h"
#include "ObjetoPuerta.h"
#include "ObjetoTrampaFlechas.h"

using namespace sf;
using namespace std;

const float tamanio = 60.f; // Se utiliza para el metodo colisiona

class CreaNiveles {
public:
	CreaNiveles();
	~CreaNiveles();
	Objeto* CrearObjeto(char c);
	void ColocarObjeto(int i, int j, Objeto* m);
	void CargarNivel(int num);
	void Actualizar(float dt);
	void Dibujar(RenderWindow &w);
	matrix<Objeto*> ObtenerMapa() const;
	
	Objeto* ObtenerObjeto(int i, int j);
	void VaciarCelda(int i, int j);
	
private:
	matrix<Objeto*> elementos;
};

#endif
