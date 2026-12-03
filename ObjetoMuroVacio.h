#ifndef OBJETOMUROVACIO_H
#define OBJETOMUROVACIO_H
#include "ObjetoMuro.h"
using namespace sf;
using namespace std;

class ObjetoMuroVacio : public ObjetoMuro {
public:
	ObjetoMuroVacio(Vector2f pos={0,0});
	bool EsSolido() override;
};

#endif
