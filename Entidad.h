#ifndef ENTIDAD_H
#define ENTIDAD_H
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include "Hitbox.h"
#include "CreaNiveles.h"
#include <functional>
#include <vector>
using namespace sf;
using namespace std;

class Entidad {
protected:
	Hitbox m_hitbox;
	Sprite m_sprite;
	
	vector<Texture> m_correr;
	float m_tiempo_correr= 0.f;
	int m_frame_correr=0;
	float m_duracion_frame_correr= 0.10;
	int m_direccion;
	
	Vector2f m_velocidad{0.f,0.f};
	Vector2f m_posicion;
	const CreaNiveles &m_crea_nivel;
public:
	Entidad(float x, float y, Hitbox hitbox, const CreaNiveles &crea_nivel);
	virtual ~Entidad() {}
	
	void Dibujar(RenderWindow &ventana);
	virtual void Actualizar(float dt) = 0;
	
	Vector2f ObtenerVelocidad();
	Vector2f ObtenerPosicion();
	
	FloatRect Rectangulo() const;
	bool EnSuelo() const;
	bool MoverEje(float dx, float dy);

	bool TocaObjeto(const FloatRect &rectangulo,const function<bool(Objeto*)> &condicion) const;
	//TocaObjeto debe recibir una lambda y crear una instancia de objeto y llamar al metodo atravez de ese objeto
	
	void ActualizarFrameMovimiento(float dt,bool corriendo);
	
	void EspejarSprite(int direccion);
	
};


#endif
