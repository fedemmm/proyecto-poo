#ifndef MUROVACIO_H
#define MUROVACIO_H
#include "Muro.h"
using namespace sf;
using namespace std;

class MuroVacio : public Muro {
public:
	MuroVacio(Vector2f pos={0,0});
	bool EsSolido() override;
};

#endif
