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
	
	while(w.isOpen()) {
		Event e;
		while(w.pollEvent(e)) {
			if(e.type == Event::Closed)
				w.close();	
		}
		
		creamuros.Actualizar();
		
		w.clear(Color(0,0,0,0));
		
		back.Dibujar(w);
		
		creamuros.Dibujar(w);
		
		w.display();
	}
	return 0;
}

