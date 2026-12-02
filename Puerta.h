#ifndef PUERTA_H
#define PUERTA_H
#include "Objeto.h"

class Puerta : public Objeto {
public:
	Puerta(Vector2f posicion={0,0});
	bool EsPuerta() override;
private:
};

#endif

