#ifndef ESCENANIVEL_H
#define ESCENANIVEL_H
#include <vector>
#include <memory>
#include "Escena.h"
#include "Fondo.h"
#include "EntidadJugador.h"
#include "CreaNiveles.h"
#include "EntidadEnemigo.h"
#include "EntidadFlecha.h"
#include <SFML/Audio.hpp>
using namespace sf;
using namespace std;

class EscenaNivel : public Escena {
public:
	EscenaNivel(bool es_ingles, int partida, int nivel);
	virtual void Actualizar(Juego &juego, float dt) override;
	virtual void Dibujar(RenderWindow &ventana) override;
	void VerificarDanio();
	void VerificarAtaque();
	void EliminarEnemigosMuertos();
	void EliminarFlechasInactivas();
	void RecolectarMoneda();
private:
	bool m_es_ingles;
	int m_partida;
	int m_nivel;
	
	//Datos a mostrar
	float m_tiempo_nivel=0.f;
	int m_monedas=0;
	Texture m_textura_vida_llena, m_textura_vida_vacia;
	Texture m_textura_moneda_llena, m_textura_moneda_vacia;
	vector<Sprite> m_sprites_vidas;
	vector<Sprite> m_sprites_monedas;
	
	Fondo m_fondo;
	CreaNiveles m_crea_niveles;
	EntidadJugador m_jugador;
	
	vector<unique_ptr<EntidadFlecha>> m_flechas;//se suman al vector cada vez que una trampa se dispara y se eliminan cuando se desactiva la flecha
	vector<unique_ptr<EntidadEnemigo>> m_enemigos;//aparecen en el constructor y se eliminan cuando muere
	//deben ser punteros porque sino al modificarel vector los sprites de cada elemento se quedan apuntando a un elemento viejo(ya que los sprites apuntan a una textura)
	//unique_ptr nos facilita el delete de los enemigos y flechas, ya que con punteros normales tendriamos que modificar el destructor y hacer el delete a mano de los elementos
	
	
	static CreaNiveles& CargarYDevolver(CreaNiveles& crea_nivel, int nivel) {
		crea_nivel.CargarNivel(nivel);
		return crea_nivel;
	}
	bool m_ya_golpeo_muro = false;//para que no rompa el muro en un solo ataque
	
	//audio
	SoundBuffer	 bufMoneda;
	Sound sonidoMoneda;
};

#endif

