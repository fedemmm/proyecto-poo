#include <iostream>
#include <SFML/Graphics.hpp>
#include "Muro.h"
#include <vector>
#include "CreaMuros.h"
#include "Fondo.h"
using namespace sf;
using namespace std;

int main(int argc, char *argv[]){
	int ancho=1920, alto=1080;
	RenderWindow w(VideoMode(ancho,alto),"Ejemplo de SFML");
	w.setFramerateLimit(60);
	
	Fondo back("Imagenes/Textura fondo 2.png");
	
	CreaMuros creamuros;
	Clock reloj;   // se crea una sola vez, antes del while
	while(w.isOpen()) {
		Event e;
		while(w.pollEvent(e)) {
			if(e.type == Event::Closed)
				w.close();	
		}
		// --- cálculo de dt ---
		float dt = reloj.restart().asSeconds();
		if (dt > 0.05f)
			dt = 0.05f; //Segun claude, para ayudarnos a calcular las fisicas de movimiento, gravedad, etc.
		
		creamuros.Actualizar();
		
		w.clear(Color(0,0,0,0));
		
		back.Dibujar(w);
		
		creamuros.Dibujar(w);
		
		w.display();
	}
	return 0;
}

