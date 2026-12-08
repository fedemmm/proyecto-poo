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
	vector<float> m_opciones_volumen_juego = {5,10,15,20,25,30,35,40,45,50,55,60,65,70,75,80,85,90,95,100};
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

