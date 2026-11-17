#ifndef TRAMPA_H
#define TRAMPA_H
#include "Objeto.h"
using namespace sf;
using namespace std;

class Trampa : public Objeto {
public:
	Trampa(string ruta, Vector2f pos);
	~Trampa();
};

#endif

