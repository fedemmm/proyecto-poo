#ifndef ESCENANIVEL_H
#define ESCENANIVEL_H
#include <vector>
#include <memory>
#include "Escena.h"
#include "EntidadJugador.h"
#include "CreaNiveles.h"
#include "EntidadEnemigo.h"
#include "EntidadFlecha.h"
#include <SFML/Audio.hpp>
using namespace sf;
using namespace std;

class EscenaNivel : public Escena {
public:
	EscenaNivel(int partida, int nivel);
	virtual void Actualizar(Juego &juego, float dt) override;
	virtual void Dibujar(RenderWindow &ventana) override;
	
private:
	// Datos de partida y nivel
	int m_partida;
	int m_nivel;
	
	// Datos de vida, monedas y tiempo
	float m_tiempo_nivel=0.f;
	Text m_texto_tiempo;
	int m_monedas=0;
	Texture m_textura_vida_llena, m_textura_vida_vacia;
	Texture m_textura_moneda_llena, m_textura_moneda_vacia;
	vector<Sprite> m_sprites_vidas;
	vector<Sprite> m_sprites_monedas;
	
	// Fondo
	Texture m_textura_fondo;
	Sprite m_sprite_fondo;
	
	// Mapa, jugador, enemigos y flechas
	CreaNiveles m_crea_niveles;
	unique_ptr<EntidadJugador> m_jugador;
	vector<unique_ptr<EntidadFlecha>> m_flechas;
	vector<unique_ptr<EntidadEnemigo>> m_enemigos;
	
	bool m_ya_golpeo_muro = false; // Para que no rompa el muro fragil en un solo ataque
	
	// Audio
	SoundBuffer	 bufMoneda;
	Sound sonidoMoneda;
	
	// Metodos particulares de EscenaNivel
	void VerificarDanio();
	void VerificarAtaque();
	void EliminarEnemigosMuertos();
	void EliminarFlechasInactivas();
	void RecolectarMoneda();
	//basicamente revisa si hay muros solidos entre el jugador y una trampa de su misma fila
	bool HayLineaDeVision(int colTrampa, int fila, int direccion, int colJugador);
	void DispararTrampas();
};

#endif

