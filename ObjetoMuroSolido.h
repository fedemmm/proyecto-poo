#ifndef OBJETOMUROSOLIDO_H
#define OBJETOMUROSOLIDO_H
#include "ObjetoMuro.h"
using namespace sf;
using namespace std;

class ObjetoMuroSolido : public ObjetoMuro {
public:
	ObjetoMuroSolido(Vector2f pos={0,0});
	bool EsSolido() override;
};

#endif

