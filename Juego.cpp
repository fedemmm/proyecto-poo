#include "Juego.h"
#include "Escena.h"
#include <SFML/Window/Event.hpp>
using namespace sf;
using namespace std;

Juego::Juego(Escena *escena):m_ventana(VideoMode(1920,1080),"Ejemplo de SFML"),m_escena(escena) {
	m_ventana.setFramerateLimit(60);
}

Juego::~Juego() {
	delete m_escena;
	delete m_proximo;
}

void Juego::Jugar() {
	Clock reloj;   // se crea una sola vez, antes del while
	while(m_ventana.isOpen()) {
		Event e;
		while(m_ventana.pollEvent(e)) {
			if(e.type == Event::Closed)
				m_ventana.close();	
		}
		// --- cálculo de dt ---
		float dt = reloj.restart().asSeconds();
		if (dt > 0.05f)
			dt = 0.05f; //Segun claude, para ayudarnos a calcular las fisicas de movimiento, gravedad, etc.
		m_ventana.clear(Color(0,0,0,0));
		m_escena->Actualizar(*this, dt);
		m_escena->Dibujar(m_ventana);
		m_ventana.display();
		if(m_proximo) {
			delete m_escena;
			m_escena = m_proximo;
			m_proximo = nullptr;
		}
	}
}

void Juego::CambiarEscena(Escena *nueva_escena) {
	m_proximo = nueva_escena;
}

Musica& Juego::ObtenerMusica() {
	return m_musica;
}
