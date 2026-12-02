#ifndef MUROFRAGIL_H
#define MUROFRAGIL_H
#include "Muro.h"
using namespace sf;
using namespace std;

class MuroFragil : public Muro {
public:
	MuroFragil(Vector2f pos={0,0});
	bool EsSolido() override;
	bool EsFragil() override;
	bool RecibirGolpe() override;
private:
	int m_golpes=0;
};

#endif

