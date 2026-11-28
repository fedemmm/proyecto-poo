#include "Jugador.h"
#include "Escalera.h"
#include "Pinche.h"
#include <SFML/Graphics/Rect.hpp>

using namespace std;
using namespace sf;

Jugador::Jugador(int vida,float x,float y, const CreaNiveles &crea_nivel):Entidad(x,y,Hitbox(40.f, 55.f, Vector2f(-8.f, -2.f)), crea_nivel){
	m_vida=vida;
	m_quieto.loadFromFile("Imagenes/Personaje/Quieto/respira_der_1.png");
	m_sprite.setTexture(m_quieto);
	
	m_salto.loadFromFile("Imagenes/Personaje/salta_der.png");
	
	m_ataque.resize(6);
	m_ataque[0].loadFromFile("Imagenes/Personaje/Atacar/ataque_der_1.png");
	m_ataque[1].loadFromFile("Imagenes/Personaje/Atacar/ataque_der_2.png");
	m_ataque[2].loadFromFile("Imagenes/Personaje/Atacar/ataque_der_3.png");
	m_ataque[3].loadFromFile("Imagenes/Personaje/Atacar/ataque_der_4.png");
	m_ataque[4].loadFromFile("Imagenes/Personaje/Atacar/ataque_der_5.png");
	m_ataque[5].loadFromFile("Imagenes/Personaje/Atacar/ataque_der_6.png");
	
	
	m_correr.resize(6);
	m_correr[0].loadFromFile("Imagenes/Personaje/Correr/correr_der_1.png");
	m_correr[1].loadFromFile("Imagenes/Personaje/Correr/correr_der_2.png");
	m_correr[2].loadFromFile("Imagenes/Personaje/Correr/correr_der_3.png");
	m_correr[3].loadFromFile("Imagenes/Personaje/Correr/correr_der_4.png");
	m_correr[4].loadFromFile("Imagenes/Personaje/Correr/correr_der_5.png");
	m_correr[5].loadFromFile("Imagenes/Personaje/Correr/correr_der_6.png");
	
	m_subir.resize(2);
	m_subir[0].loadFromFile("Imagenes/Personaje/Escalar/escala_der_1.png");
	m_subir[1].loadFromFile("Imagenes/Personaje/Escalar/escala_der_2.png");
	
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
	const float velocidad_maxima = 300.f;
	const float aceleracion = 6000.f;
	const float gravedad = 1800.f;
	const float velocidad_caida_maxima = 7000.f;
	const float velocidad_salto = -570.f;
	const float velocidad_escalera= 200.f;
	
	
	if (m_tiempo_invulnerable > 0.f) m_tiempo_invulnerable -= dt; //hace que baje el tiempo de invulnerabilidad si es que esta en ese estado
	bool aturdido= m_tiempo_invulnerable>0.f;
	
	if(m_atacando) ActualizarFrameAtaque(dt);
	
	
	bool en_suelo = EnSuelo();
	bool en_escalera= TocaObjeto(Rectangulo(),[](Objeto *o){ return o->EsEscalera(); });//lambda para poder usar el metodo dentro de TocaObjeto
	
	// Horizontal
	int direccion=0;//uso una variable auxiliar para que se guarde la ultima direccion si no se mueve
	
	if(!aturdido){
		
	if (Keyboard::isKeyPressed(Right)){ 
		direccion = 1;
		m_direccion=direccion;
		EspejarSprite(direccion);
	}
	if (Keyboard::isKeyPressed(Left)){
		direccion = -1;
		m_direccion=direccion;
		EspejarSprite(direccion);
	}
	if (Keyboard::isKeyPressed(Attack) and !m_atacando) IniciarAtaque();
	
	}
	
	if (direccion != 0.f) {
		m_velocidad.x += direccion * aceleracion * dt;
		if (m_velocidad.x >  velocidad_maxima) m_velocidad.x = velocidad_maxima;
		if (m_velocidad.x < -velocidad_maxima) m_velocidad.x = -velocidad_maxima;
	} else {
		m_velocidad.x = 0.f;
	}
	//  salto o gravedad
	
	if (en_suelo and !en_escalera) {
		if (m_velocidad.y > 0.f) m_velocidad.y = 0.f;// apoyado: no acumular caída
		if (Keyboard::isKeyPressed(Jump) and !aturdido) m_velocidad.y = velocidad_salto;
	}else if((en_suelo and en_escalera) or en_escalera){
		
		if(Keyboard::isKeyPressed(Up) and !aturdido){
			MoverEje(0.f,-velocidad_escalera * dt);
		}
		if(Keyboard::isKeyPressed(Down) and !aturdido){
			MoverEje(0.f,velocidad_escalera * dt);
		}
		m_velocidad.y=0; //reseteo la velocidad en y porque sino se acumula al caer de una escalera y volver a la misma escalera
	}else{
		m_velocidad.y += gravedad * dt;
		if (m_velocidad.y > velocidad_caida_maxima) m_velocidad.y = velocidad_caida_maxima;
	}
	// 4. Mover eje por eje
	if(!aturdido) MoverEje(m_velocidad.x * dt, 0.f);
	
	if(!en_escalera) MoverEje(0.f, m_velocidad.y * dt);
	
	bool corriendo= direccion!=0 and EnSuelo() and !en_escalera;//si se mueve en el piso y no esta en escalera
	bool escalando= en_escalera and (Keyboard::isKeyPressed(Up) or Keyboard::isKeyPressed(Down));
	
	
	if(!m_atacando){
		if(en_escalera) ActualizarFrameEscalar(dt,escalando);
		
		if(!EnSuelo() and !en_escalera){
			m_tiempo_correr = 0.f;
			m_frame_correr = 0;
			m_sprite.setTexture(m_salto);//salta y reinicia la animacion de correr
			EspejarSprite(m_direccion);
		}else if(!en_escalera){
		ActualizarFrameMovimiento(dt,corriendo);//solo actualizo el movimiento cuando no esta atacando
		}
	}
}


void Jugador::RecibirDanio(){
	if (m_tiempo_invulnerable > 0.f) return;
	
	SumarVida(-1);
	m_tiempo_invulnerable = 1.0f;
	TerminarAtaque();
}


bool Jugador::EstaVivo(){
	if(m_vida>0) return true;
	return false;
}
bool Jugador::EstaAtacando(){
	return m_atacando;
}

FloatRect Jugador::HitboxAtaque(){
	FloatRect caja= Rectangulo();
	if(m_direccion== -1){
		return FloatRect(caja.left-60.f,caja.top,60.f,caja.height);
	}else return FloatRect(caja.left+caja.width,caja.top,60.f,caja.height);
}

void Jugador::IniciarAtaque(){
	
	if(m_atacando) return;
	m_atacando=true;
	
	m_tiempo_ataque=0.f;
	m_frame_ataque=0;
	
	m_sprite.setTexture(m_ataque[0]);//como inicia el ataque pongo el primer frame
	EspejarSprite(m_direccion);//lo apunto hacia donde se dirija el jugador
}

void Jugador::ActualizarFrameAtaque(float dt){
	
	m_tiempo_ataque+=dt;
	
	if(m_tiempo_ataque>=m_duracion_frame_ataque*6){
		TerminarAtaque();
		return;
	}
	
	m_frame_ataque = m_tiempo_ataque/m_duracion_frame_ataque;//frame es el indice actual de la animacion
	
	m_sprite.setTexture(m_ataque[m_frame_ataque]);//cargo la textura de ese frame
	EspejarSprite(m_direccion);//por las dudas se gire el personaje
}

void Jugador::TerminarAtaque(){
	if(!m_atacando) return;
	m_atacando=false;
	m_tiempo_ataque=0.f;
	m_frame_ataque=0;
	
	m_sprite.setTexture(m_quieto);
	EspejarSprite(m_direccion);
}


void Jugador::ActualizarFrameMovimiento(float dt,bool corriendo){
	
	if(!corriendo){
		m_tiempo_correr=0;
		m_frame_correr=0;
		m_sprite.setTexture(m_quieto);
	}else{
	
	m_tiempo_correr+=dt;
	
	while (m_tiempo_correr >= m_duracion_frame_correr) {
		m_tiempo_correr -= m_duracion_frame_correr;
		m_frame_correr = (m_frame_correr + 1) % m_correr.size();
	}
	//usamos while para que solo avanze un cuadro si tiene el tiempo necesario para hacerlo
	m_sprite.setTexture(m_correr[m_frame_correr]);
	
	}
	
	EspejarSprite(m_direccion);
}

void Jugador::ActualizarFrameEscalar(float dt,bool subiendo){
	
	if(!subiendo){
		m_tiempo_subir=0;
		m_frame_subir=0;
	}else{
		
		m_tiempo_subir+=dt;
		
		while (m_tiempo_subir >= m_duracion_frame_subir) {
			m_tiempo_subir -= m_duracion_frame_subir;
			m_frame_subir = (m_frame_subir + 1) % m_subir.size();
		}
		m_sprite.setTexture(m_subir[m_frame_subir]);
	}
	EspejarSprite(m_direccion);
}
