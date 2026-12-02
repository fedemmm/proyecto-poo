#ifndef ESCENANIVEL_H
#define ESCENANIVEL_H
#include <vector>
#include <memory>
#include "Escena.h"
#include "Fondo.h"
#include "Jugador.h"
#include "CreaNiveles.h"
#include "Enemigo.h"
#include "Flecha.h"
using namespace sf;
using namespace std;

class EscenaNivel : public Escena {
public:
	EscenaNivel(int partida, int nivel);
	virtual void Actualizar(Juego &juego, float dt) override;
	virtual void Dibujar(RenderWindow &ventana) override;
	void VerificarDanio();
	void VerificarAtaque();
	void EliminarEnemigosMuertos();
	void EliminarFlechasInactivas();
	
private:
	int m_partida;
	int m_nivel;
	
	Fondo m_fondo;
	CreaNiveles m_crea_niveles;
	Jugador m_jugador;
	
	vector<unique_ptr<Flecha>> m_flechas;//se suman al vector cada vez que una trampa se dispara y se eliminan cuando se desactiva la flecha
	vector<unique_ptr<Enemigo>> m_enemigos;//aparecen en el constructor y se eliminan cuando muere
	//deben ser punteros porque sino al modificarel vector los sprites de cada elemento se quedan apuntando a un elemento viejo(ya que los sprites apuntan a una textura)
	//unique_ptr nos facilita el delete de los enemigos y flechas, ya que con punteros normales tendriamos que modificar el destructor y hacer el delete a mano de los elementos
	
	
	static CreaNiveles& CargarYDevolver(CreaNiveles& crea_nivel, int nivel) {
		crea_nivel.CargarNivel(nivel);
		return crea_nivel;
	}
};

#endif

