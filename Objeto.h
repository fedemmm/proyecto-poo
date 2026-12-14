#ifndef OBJETO_H
#define OBJETO_H
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/System/Vector2.hpp>
using namespace sf;
using namespace std;

class Objeto {
public:
	Objeto(string ruta, Vector2f m_posicion);
	virtual ~Objeto();
	Objeto(const Objeto& otro);
	Objeto& operator=(const Objeto& otro);
	void virtual Actualizar(float dt);
	void Dibujar(RenderWindow &w);
	void ModificarPosicion(Vector2f posicion);
	float LongLado();
	virtual bool EsSolido();
	virtual bool EsEscalera();
	virtual bool EsPinche();
	virtual bool EsPuerta();
	virtual bool EsFragil();
	virtual bool EsMoneda();
	virtual bool EsTrampaFlechas();
	virtual bool RecibirGolpe(); //devuelve true si el objeto se tiene que romper
	void CambiarTextura(string ruta);
	
protected:
	Sprite m_sprite;
	
private:
	Texture m_textura; Vector2f m_posicion; float m_lado;
};

#endif

