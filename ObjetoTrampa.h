#ifndef OBJETOTRAMPA_H
#define OBJETOTRAMPA_H
#include "Objeto.h"
using namespace sf;
using namespace std;

class ObjetoTrampa : public Objeto {
public:
	ObjetoTrampa(string ruta, Vector2f pos);
	~ObjetoTrampa();
};

#endif

