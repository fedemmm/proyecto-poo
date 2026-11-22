#ifndef ESCALERA_H
#define ESCALERA_H
#include "Objeto.h"
using namespace sf;
using namespace std;

class Escalera : public Objeto {
public:
	Escalera(Vector2f pos={0,0});
	bool EsEscalera() override;
};

#endif

