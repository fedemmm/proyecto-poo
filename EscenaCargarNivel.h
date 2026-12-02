#ifndef ESCENACARGARNIVEL_H
#define ESCENACARGARNIVEL_H
#include "Escena.h"
using namespace sf;
using namespace std;

class EscenaCargarNivel : public Escena {
public:
	EscenaCargarNivel(int partida);
	void Actualizar(Juego &juego, float dt) override;
	void Dibujar(RenderWindow &ventana) override;
private:
	bool EsSeleccionable(int posible_indice) override;
	void ActualizarColoresOpciones() override;
	int m_partida;
	// Datos de la partida
	struct Datos {
		bool completado;
		int monedas;
		int tiempo;
	};
	vector<Datos> m_datos;
	vector<Text> m_informacion;
};

#endif

