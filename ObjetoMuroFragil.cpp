#include "ObjetoMuroFragil.h"
using namespace sf;
using namespace std;

ObjetoMuroFragil::ObjetoMuroFragil(Vector2f pos) : ObjetoMuro("Imagenes/Muros/Textura muro fragil gris.png", pos) {}
bool ObjetoMuroFragil::EsSolido() {
	return true;
}

bool ObjetoMuroFragil::EsFragil(){
	return true;
}
bool ObjetoMuroFragil::RecibirGolpe(){
	
	m_golpes++;
	if(m_golpes == 1){
		CambiarTextura("Imagenes/Muros/Textura muro muy fragil gris.png");
		return false;
	}
	return true; //aca seria el segundo golpe entonces se rompe
}
