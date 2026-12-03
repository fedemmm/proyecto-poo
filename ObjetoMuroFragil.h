#ifndef OBJETOMUROFRAGIL_H
#define OBJETOMUROFRAGIL_H
#include "ObjetoMuro.h"
using namespace sf;
using namespace std;

class ObjetoMuroFragil : public ObjetoMuro {
public:
	ObjetoMuroFragil(Vector2f pos={0,0});
	bool EsSolido() override;
	bool EsFragil() override;
	bool RecibirGolpe() override;
private:
	int m_golpes=0;
};

#endif

