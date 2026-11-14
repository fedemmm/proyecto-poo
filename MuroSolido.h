#ifndef MUROSOLIDO_H
#define MUROSOLIDO_H
#include "Muro.h"
using namespace sf;
using namespace std;

class MuroSolido : public Muro {
public:
	MuroSolido(float escala, int posx=0, int posy=0);
};

#endif

