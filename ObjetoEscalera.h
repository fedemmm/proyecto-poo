#ifndef OBJETOESCALERA_H
#define OBJETOESCALERA_H
#include "Objeto.h"
using namespace sf;
using namespace std;

class ObjetoEscalera : public Objeto {
public:
	ObjetoEscalera(Vector2f pos={0,0});
	bool EsEscalera() override;
};

#endif

