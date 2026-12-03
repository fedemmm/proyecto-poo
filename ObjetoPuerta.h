#ifndef OBJETOPUERTA_H
#define OBJETOPUERTA_H
#include "Objeto.h"

class ObjetoPuerta : public Objeto {
public:
	ObjetoPuerta(Vector2f posicion={0,0});
	bool EsPuerta() override;
private:
};

#endif

