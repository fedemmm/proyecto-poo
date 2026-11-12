#include <iostream>
#include <SFML/Graphics.hpp>
#include "Muro.h"
#include <vector>
using namespace sf;
using namespace std;

int main(int argc, char *argv[]){
	int ancho=1920, alto=1080;
	RenderWindow w(VideoMode(ancho,alto),"Ejemplo de SFML");
	w.setFramerateLimit(60);
	
	Texture fondo;
	fondo.loadFromFile("Imagenes/Textura fondo.png");
	Sprite back;
	back.setTexture(fondo);
	back.setPosition(0,0);
	back.setScale(1.39535,1.40625);
	
	vector<Muro> muritos;
	for (int i=0; i<30; i++) {
		Muro m;
		m.ModifPos(i*m.LongLado(),0);
		muritos.push_back(m);
	}
	while(w.isOpen()) {
		Event e;
		while(w.pollEvent(e)) {
			if(e.type == Event::Closed)
				w.close();	
		}
		
		for (int i=0; i<30; i++) {
			muritos[i].Actualizar();
		}
		
		w.clear(Color(0,0,0,0));
		w.draw(back);
		
		for (int i=0; i<30; i++) {
			muritos[i].Dibujar(w);
		}
		
		w.display();
	}
	return 0;
}

