#include "Jugador.h"
#include "Escalera.h"

#include <iostream>
using namespace std;
using namespace sf;

Jugador::Jugador(int vida,float x,float y, const CreaNiveles &crea_nivel):Entidad(x,y,Hitbox(40.f, 55.f, Vector2f(-8.f, -10.f)), crea_nivel){
	m_vida=vida;
	m_quieto.loadFromFile("Imagenes/Caballero.png");
	m_sprite.setTexture(m_quieto);
}
int Jugador::ObtenerVida(){
	return m_vida;
}
void Jugador::ModificarVida(int vida){
	m_vida=vida;
}

void Jugador::Actualizar(float dt) {
	const float velocidad_maxima = 300.f;
	const float aceleracion = 1000.f;
	const float gravedad = 1200.f;
	const float velocidad_caida_maxima = 5000.f;
	const float velocidad_salto = -400.f;
	const float velocidad_escalera= 200.f;
	
	// 1. ¿Está apoyado? Se consulta antes de mover nada
	bool en_suelo = EnSuelo();
	bool en_escalera= TocaEscalera(Rectangulo());
	
	// 2. Horizontal (igual que antes)

	float direccion = 0.f;
	if (Keyboard::isKeyPressed(Right)) direccion += 1.f;
	if (Keyboard::isKeyPressed(Left))  direccion -= 1.f;
	
	
	if (direccion != 0.f) {
		m_velocidad.x += direccion * aceleracion * dt;
		if (m_velocidad.x >  velocidad_maxima) m_velocidad.x = velocidad_maxima;
		if (m_velocidad.x < -velocidad_maxima) m_velocidad.x = -velocidad_maxima;
	} else {
		m_velocidad.x = 0.f;
	}
	
	// 3. Vertical: salto o gravedad
	if (en_suelo and !en_escalera) {
		if (m_velocidad.y > 0.f) m_velocidad.y = 0.f;          // apoyado: no acumular caída
		if (Keyboard::isKeyPressed(Jump)) m_velocidad.y = velocidad_salto;
	}else if((en_suelo and en_escalera) or en_escalera){
		
		if(Keyboard::isKeyPressed(Up)){
			MoverEje(0.f,-velocidad_escalera * dt);
		}
		if(Keyboard::isKeyPressed(Down)){
			MoverEje(0.f,velocidad_escalera * dt);
		}
		m_velocidad.y=0; //reseteo la velocidad en y porque sino se acumula al caer de una escalera y volver a la misma escalera
	}else{
		m_velocidad.y += gravedad * dt;
		if (m_velocidad.y > velocidad_caida_maxima) m_velocidad.y = velocidad_caida_maxima;
	}
	// 4. Mover eje por eje
	MoverEje(m_velocidad.x * dt, 0.f);
	
	if(!en_escalera)MoverEje(0.f, m_velocidad.y * dt);
}


bool Jugador::TocaEscalera(const FloatRect &rectangulo)const{
	const matrix<Objeto*> &mapa = m_crea_nivel.ObtenerMapa();
	int ancho = mapa.size(0);
	int alto = mapa.size(1);
	
	int i0 = rectangulo.left / tamanio;
	int j0 = rectangulo.top / tamanio;
	int i1 = (rectangulo.left + rectangulo.width) / tamanio;
	int j1 = (rectangulo.top + rectangulo.height) / tamanio;
	
	for (int i = i0; i <= i1; i++) {
		for (int j = j0; j <= j1; j++) {
			FloatRect celda(i * tamanio, j * tamanio, tamanio, tamanio);
			if (!rectangulo.intersects(celda))
				continue;
			
			if (i < 0 or i >= ancho or j < 0 or j >= alto)
				return true;          // fuera del mapa: se trata como pared
			
			Objeto *objeto = mapa[i][j];
			if (objeto == nullptr)
				return true;          // celda sin cargar: nivel incompleto
			
			if (objeto->EsEscalera()) //chequea si el objeto es de tipo escalera
				return true;
		}
	}
	return false;
}
