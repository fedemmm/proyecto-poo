#ifndef ESCENAOPCIONES_H
#define ESCENAOPCIONES_H
#include "Escena.h"
using namespace sf;
using namespace std;

class EscenaOpciones : public Escena {
public:
	EscenaOpciones(bool es_ingles);
	void Actualizar(Juego &juego, float dt) override;
	void Dibujar(RenderWindow &ventana) override;
private:
	bool m_es_ingles;
	// Idioma
	vector<string> m_opciones_idiomas = {"Espanol", "English"};
	Text m_texto_idioma;
	int m_indice_idioma_seleccionado;
};

#endif

