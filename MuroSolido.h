#ifndef MUROSOLIDO_H
#define MUROSOLIDO_H
#include "Muro.h"
using namespace sf;
using namespace std;

class MuroSolido : public Muro {
public:
	MuroSolido(Vector2f pos={0,0});
	bool EsSolido() override;
};

#endif

