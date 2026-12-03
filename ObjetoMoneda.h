#ifndef OBJETOMONEDA_H
#define OBJETOMONEDA_H
#include "Objeto.h"
using namespace sf;
using namespace std;

class ObjetoMoneda : public Objeto {
	
public:
	ObjetoMoneda(Vector2f pos={0,0});
	bool EsMoneda() override;
};

#endif

