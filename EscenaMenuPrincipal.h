#ifndef ESCENAMENUPRINCIPAL_H
#define ESCENAMENUPRINCIPAL_H
#include "Escena.h"
using namespace sf;
using namespace std;

class EscenaMenuPrincipal : public Escena {
public:
	EscenaMenuPrincipal(bool es_ingles);
	void Actualizar(Juego &juego, float dt) override;
	void Dibujar(RenderWindow &ventana) override;
private:
	void ActualizarColoresOpciones() override;
	bool EsSeleccionable(int posible_indice) override;
	bool m_nueva_partida_habilitada;
	bool m_es_ingles;
};

#endif
