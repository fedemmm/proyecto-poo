#include "EntidadJugador.h"
#include "ObjetoEscalera.h"
#include "ObjetoTrampaPinche.h"
#include <SFML/Graphics/Rect.hpp>


using namespace std;
using namespace sf;

//todos los metodos actualizar frame usan setTexture(textura,true), el bool true indica que debe utilizar una textura de diferente
//tamaño en pixeles, sirve para las animaciones, lo indico claude por un bug que recortaba los pngs de las animaciones

EntidadJugador::EntidadJugador(int vida,float x,float y, const CreaNiveles &crea_nivel, float volumen_juego):Entidad(x,y,Hitbox(40.f, 55.f, Vector2f(-8.f, -2.f)), crea_nivel){
	m_vida=vida;
	
	m_quieto.resize(4);
	m_quieto[0].loadFromFile("Imagenes/Personaje/Quieto/respira_der_1.png");
	m_quieto[1].loadFromFile("Imagenes/Personaje/Quieto/respira_der_2.png");
	m_quieto[2].loadFromFile("Imagenes/Personaje/Quieto/respira_der_3.png");
	m_quieto[3].loadFromFile("Imagenes/Personaje/Quieto/respira_der_4.png");
	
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
	
	m_aturdido.resize(3);
	m_aturdido[0].loadFromFile("Imagenes/Personaje/Aturdido/aturdido_1.png");
	m_aturdido[1].loadFromFile("Imagenes/Personaje/Aturdido/aturdido_2.png");
	m_aturdido[2].loadFromFile("Imagenes/Personaje/Aturdido/aturdido_3.png");
	
	m_entrar.resize(2);
	m_entrar[0].loadFromFile("Imagenes/Personaje/Caminar adentro/adentro_camina_1.png");
	m_entrar[1].loadFromFile("Imagenes/Personaje/Caminar adentro/adentro_camina_2.png");
	
	//audio
	bufAtaque.loadFromFile("Audio/Personaje/Ataque.wav");
	sonidoAtaque.setBuffer(bufAtaque);
	sonidoAtaque.setVolume(volumen_juego);

	bufCorrer.loadFromFile("Audio/Personaje/Correr.wav");
	sonidoCorrer.setBuffer(bufCorrer);
	sonidoCorrer.setVolume(volumen_juego);
	sonidoCorrer.setLoop(true);
}
int EntidadJugador::ObtenerVida(){
	return m_vida;
}
void EntidadJugador::SumarVida(int vida){
	if(vida<0 and abs(vida)>m_vida){
		m_vida=0;
	}else m_vida+=vida;
}

void EntidadJugador::Actualizar(float dt) {
	const float velocidad_maxima = 300.f;
	const float aceleracion = 6000.f;
	const float gravedad = 1800.f;
	const float velocidad_caida_maxima = 7000.f;
	const float velocidad_salto = -570.f;
	const float velocidad_escalera= 200.f;
	
	if (m_tiempo_invulnerable > 0.f) m_tiempo_invulnerable -= dt; //hace que baje el tiempo de invulnerabilidad si es que esta en ese estado
	bool aturdido= m_tiempo_invulnerable>0.f;
	ActualizarFrameStun(dt,aturdido);
	
	if(EntrarPuerta(dt)) return;
	
	if(m_atacando and !aturdido) ActualizarFrameAtaque(dt);
	
	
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
		
	} else if (aturdido) {
		if (en_suelo and m_velocidad.y >= 0.f) {
			m_velocidad.x = 0.f;
		} else {
			m_velocidad.x = -m_direccion * 250.f;
		}
	} else {
		m_velocidad.x = 0.f;
	}
	
	if (en_suelo and !en_escalera) {
		if (m_velocidad.y > 0.f) m_velocidad.y = 0.f;// apoyado: no acumular caída
		if (Keyboard::isKeyPressed(Jump) and !aturdido){
			m_velocidad.y = velocidad_salto;
		}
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
	
	MoverEje(m_velocidad.x * dt, 0.f);
	
	if(!en_escalera) MoverEje(0.f, m_velocidad.y * dt);
	
	bool corriendo= direccion!=0 and EnSuelo() and !en_escalera;//si se mueve en el piso y no esta en escaler
	bool escalando= en_escalera and (Keyboard::isKeyPressed(Up) or Keyboard::isKeyPressed(Down));
	
	ActualizarSonidoCorrer(corriendo and !m_atacando and !aturdido and !escalando);
	
	if(!m_atacando and !aturdido){
		if(en_escalera) ActualizarFrameEscalar(dt,escalando);
		
		if(!EnSuelo() and !en_escalera){
			m_tiempo_correr = 0.f;
			m_frame_correr = 0;
			m_sprite.setTexture(m_salto);//salta y reinicia la animacion de correr
			EspejarSprite(m_direccion);
		}else if(!en_escalera){
		Entidad::ActualizarFrameMovimiento(dt,corriendo);//solo actualizo el movimiento cuando no esta atacando
		}
	}
	if(!en_escalera and !m_atacando and EnSuelo() and !aturdido and !corriendo){
		m_inmovil=true;
	}else m_inmovil=false;
	ActualizarFrameQuieto(dt,m_inmovil);
}

void EntidadJugador::RecibirDanio(){
	if (m_tiempo_invulnerable > 0.f) return;
	
	SumarVida(-1);
	m_tiempo_invulnerable = 3.f;
	TerminarAtaque();
	m_velocidad.y= -650.f;//knockback hacia arriba
	m_velocidad.x= -m_direccion * 250.f;//knockback eje x
}


bool EntidadJugador::EstaVivo(){
	if(m_vida>0) return true;
	return false;
}
bool EntidadJugador::EstaAtacando(){
	return m_atacando;
}

FloatRect EntidadJugador::HitboxAtaque(){
	FloatRect caja= Rectangulo();
	if(m_direccion== -1){
		return FloatRect(caja.left-50.f,caja.top,50.f,caja.height);
	}else return FloatRect(caja.left+caja.width,caja.top,50.f,caja.height);
}

void EntidadJugador::IniciarAtaque(){
	
	if(m_atacando) return;
	m_atacando=true;
	sonidoAtaque.play();
	
	m_tiempo_ataque=0.f;
	m_frame_ataque=0;
	
	m_sprite.setTexture(m_ataque[0],true);//como inicia el ataque pongo el primer frame
	EspejarSprite(m_direccion);//lo apunto hacia donde se dirija el jugador
}

void EntidadJugador::ActualizarFrameAtaque(float dt){
	
	m_tiempo_ataque+=dt;
	
	if(m_tiempo_ataque>=m_duracion_frame_ataque*6){
		TerminarAtaque();
		return;
	}
	
	m_frame_ataque = m_tiempo_ataque/m_duracion_frame_ataque;//frame es el indice actual de la animacion
	
	m_sprite.setTexture(m_ataque[m_frame_ataque],true);//cargo la textura de ese frame
	EspejarSprite(m_direccion);//por las dudas se gire el personaje
}

void EntidadJugador::TerminarAtaque(){
	if(!m_atacando) return;
	m_atacando=false;
	m_tiempo_ataque=0.f;
	m_frame_ataque=0;
	
	EspejarSprite(m_direccion);
}



void EntidadJugador::ActualizarFrameEscalar(float dt,bool subiendo){
	
	if(!subiendo){
		m_tiempo_subir=0;
		m_frame_subir=0;
	}else{
		
		m_tiempo_subir+=dt;
		
		while (m_tiempo_subir >= m_duracion_frame_subir) {
			m_tiempo_subir -= m_duracion_frame_subir;
			m_frame_subir = (m_frame_subir + 1) % m_subir.size();
		}
		m_sprite.setTexture(m_subir[m_frame_subir],true);
	}
	EspejarSprite(m_direccion);
}


void EntidadJugador::ActualizarFrameStun(float dt,bool aturdido){
	
	if(!aturdido){
		m_tiempo_stun = 0;
		m_frame_stun = 0;
	}else{
		
		m_tiempo_stun += dt;
		
		while (m_tiempo_stun >= m_duracion_frame_stun) {
			m_tiempo_stun -= m_duracion_frame_stun;
			m_frame_stun = (m_frame_stun + 1) % m_aturdido.size();
		}
		m_sprite.setTexture(m_aturdido[m_frame_stun], true);
	}
	EspejarSprite(m_direccion);
}

void EntidadJugador::ActualizarFrameQuieto(float dt,bool inmovil){
	
	if(!inmovil){
		m_tiempo_quieto = 0.f;
		m_frame_quieto = 0;
	}else{
		m_tiempo_quieto += dt;
		
		while (m_tiempo_quieto >= m_duracion_frame_quieto) {
			m_tiempo_quieto -= m_duracion_frame_quieto;
			m_frame_quieto = (m_frame_quieto + 1) % m_quieto.size();
		}
		m_sprite.setTexture(m_quieto[m_frame_quieto], true);
	}
	EspejarSprite(m_direccion);
}

bool EntidadJugador::EntrarPuerta(float dt){
	
	bool tocando_puerta = TocaObjeto(Rectangulo(), [](Objeto *o){ return o->EsPuerta(); });
	bool tecla_presionada = Keyboard::isKeyPressed(Interact);
	
	bool inicio_interaccion = tecla_presionada and !m_interact_anterior; //flanco de subida
	m_interact_anterior = tecla_presionada;
	//solucion de claude para no tener que dejar la tecla E presionada durante la animacion
	
	if(!m_entrando){
		if(tocando_puerta and inicio_interaccion){
			m_entrando = true; //a partir de acá ya no importa si soltás la tecla
			m_tiempo_entrar = 0.f;
			m_frame_entrar = 0;
		} else {
			return false;
		}
	}
		m_tiempo_total_entrar+=dt;
	m_tiempo_entrar += dt;
	while(m_tiempo_entrar >= m_duracion_frame_entrar){
		m_tiempo_entrar -= m_duracion_frame_entrar;
		m_frame_entrar = (m_frame_entrar + 1) % m_entrar.size();
	}
	
	m_sprite.setTexture(m_entrar[m_frame_entrar], true);
	
	if(m_tiempo_total_entrar >= 2.f) m_entro_puerta = true;
	
	return true;
}
bool EntidadJugador::TerminoEntrarPuerta(){
	return m_entro_puerta;
}

void EntidadJugador::ActualizarSonidoCorrer(bool estaCorriendo){
	if (estaCorriendo and !corriendoAnterior) {
		sonidoCorrer.play();
	} else if (!estaCorriendo and corriendoAnterior) {
		sonidoCorrer.stop();
	}
	corriendoAnterior = estaCorriendo;
}
