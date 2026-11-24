#include "Jugador.h"
#include "Escalera.h"
#include "Pinche.h"

using namespace std;
using namespace sf;

Jugador::Jugador(int vida,float x,float y, const CreaNiveles &crea_nivel):Entidad(x,y,Hitbox(40.f, 55.f, Vector2f(-8.f, -2.f)), crea_nivel){
	m_vida=vida;
	m_quieto.loadFromFile("Imagenes/Caballero.png");
	m_sprite.setTexture(m_quieto);
}
int Jugador::ObtenerVida(){
	return m_vida;
}
void Jugador::SumarVida(int vida){
	if(vida<0 and abs(vida)>m_vida){
		m_vida=0;
	}else m_vida+=vida;
}

void Jugador::Actualizar(float dt) {
	const float velocidad_maxima = 400.f;
	const float aceleracion = 1500.f;
	const float gravedad = 1400.f;
	const float velocidad_caida_maxima = 6000.f;
	const float velocidad_salto = -500.f;
	const float velocidad_escalera= 300.f;
	
	
	if (m_tiempo_invulnerable > 0.f) m_tiempo_invulnerable -= dt; //hace que baje el tiempo de invulnerabilidad si es que esta en ese estado
	
	// 1. ¿Está apoyado? Se consulta antes de mover nada
	bool en_suelo = EnSuelo();
	bool en_escalera= TocaObjeto(Rectangulo(),[](Objeto *o){ return o->EsEscalera(); });
	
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


void Jugador::RecibirDanio(){
	if (m_tiempo_invulnerable > 0.f) return;
	
	SumarVida(-1);
	m_tiempo_invulnerable = 1.0f;
}


bool Jugador::EstaVivo(){
	if(m_vida>0) return true;
	return false;
}

