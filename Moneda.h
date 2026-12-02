#ifndef MONEDA_H
#define MONEDA_H
#include "Objeto.h"
using namespace sf;
using namespace std;

class Moneda : public Objeto {
	
public:
	Moneda(Vector2f pos={0,0});
	bool EsMoneda() override;
};

#endif

