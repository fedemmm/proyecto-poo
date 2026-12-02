#include "MuroFragil.h"
using namespace sf;
using namespace std;

MuroFragil::MuroFragil(Vector2f pos):Muro("Imagenes/Muros/Textura muro fragil gris.png", pos) {}
bool MuroFragil::EsSolido() {
	return true;
}

bool MuroFragil::EsFragil(){
	return true;
}
bool MuroFragil::RecibirGolpe(){
	
	m_golpes++;
	if(m_golpes == 1){
		CambiarTextura("Imagenes/Muros/Textura muro muy fragil gris.png");
		return false;
	}
	return true; //aca seria el segundo golpe entonces se rompe
}
