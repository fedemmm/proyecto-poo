#ifndef OBJETOTRAMPAFLECHAS_H
#define OBJETOTRAMPAFLECHAS_H
#include "ObjetoTrampa.h"
using namespace sf;
using namespace std;

class ObjetoTrampaFlechas :public ObjetoTrampa{
private:
	int m_direccion;
	float m_cooldown= 5.f;
	float m_tiempo_restante= 0.f;
public:
	ObjetoTrampaFlechas(int direccion);  // direccion: +1 derecha, -1 izquierda
	
	bool EsSolido() override;
	bool EsTrampaFlechas() override;
	void Actualizar(float dt) override;
	
	bool PuedeDisparar();
	void Disparar();
	int Direccion();
};



#endif
