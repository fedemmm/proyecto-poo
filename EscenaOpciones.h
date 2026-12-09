#ifndef ESCENAOPCIONES_H
#define ESCENAOPCIONES_H
#include "Escena.h"
#include <vector>
using namespace sf;
using namespace std;

class EscenaOpciones : public Escena {
public:
	EscenaOpciones();
	void Actualizar(Juego &juego, float dt) override;
	void Dibujar(RenderWindow &ventana) override;
private:
	// Volumen musica
	Text m_texto_volumen_musica;
	int m_indice_volumen_musica_seleccionado;
	// Volumen juego
	Text m_texto_volumen_juego;
	int m_indice_volumen_juego_seleccionado;
	// Idioma
	vector<string> m_opciones_idiomas = {"Espanol", "English"};
	Text m_texto_idioma;
	int m_indice_idioma_seleccionado;
	// Informacion de Opciones.txt
	vector<string> m_informacion;
};

#endif

