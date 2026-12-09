#include "EscenaPerdedor.h"
#include "EscenaNivel.h"
#include "EscenaCargarNivel.h"

using namespace sf;
using namespace std;

EscenaPerdedor::EscenaPerdedor(int partida, int nivel) : m_partida(partida), m_nivel(nivel) {
	// Constructores
	vector<string> etiquetas;
	if (m_es_ingles) {
		etiquetas.push_back("Retry");
		etiquetas.push_back("Exit");
	} else {
		etiquetas.push_back("Reintentar");
		etiquetas.push_back("Salir");
	}
	ConstructorTextoTituloYOpciones(etiquetas);
	// Carga de fondo
	m_textura_fondo_perdedor.loadFromFile("Imagenes/Textura fondo escena perdedor.png");
	m_sprite_fondo_perdedor.setTexture(m_textura_fondo_perdedor);
	m_sprite_fondo_perdedor.setPosition(0.f, -250.f);
	// Carga de personaje
	m_textura_personaje_perdedor.loadFromFile("Imagenes/Personaje/Muerto/caido_der.png");
	m_sprite_personaje_perdedor.setTexture(m_textura_personaje_perdedor);
	m_sprite_personaje_perdedor.setPosition(800,690);
	m_sprite_personaje_perdedor.setScale(-6,6);
	// Titulo
	m_mensaje_perdedor.setFont(m_fuente_opciones);
	if (m_es_ingles) {
		m_mensaje_perdedor.setString("Defeat");
	} else {
		m_mensaje_perdedor.setString("Derrota");
	}
	m_mensaje_perdedor.setCharacterSize(48);
	m_mensaje_perdedor.setFillColor(Color::White);
	m_mensaje_perdedor.setOutlineColor(Color::Black);
	m_mensaje_perdedor.setOutlineThickness(3.5);
	// Panel
	float ancho_panel = m_mensaje_perdedor.getLocalBounds().width + 80;
	m_panel.setSize(Vector2f(ancho_panel, 400));
	m_panel.setPosition(1300, 350);
	m_panel.setFillColor(Color(20, 20, 30, 230));
	m_panel.setOutlineColor(Color::Black);
	m_panel.setOutlineThickness(10);
	
	CentrarEnPanel(m_mensaje_perdedor, 420);
	// Opciones
	for (size_t i=0; i<m_opciones.size(); i++) {
		m_opciones[i].setCharacterSize(24);
		m_opciones[i].setOutlineThickness(2);
		CentrarEnPanel(m_opciones[i], 575.f + i * 80.f);
	}
	ActualizarColoresOpciones();
	// Sonido
	m_buf_derrota.loadFromFile("Audio/Escenas/Sonido de derrota.ogg");
	m_sonido_derrota.setBuffer(m_buf_derrota);
	m_sonido_derrota.setVolume(m_volumen_musica);
	m_sonido_derrota.play();
}

void EscenaPerdedor::Actualizar(Juego &juego, float dt) {
	// Musica
	ActualizarMusica(juego, "Audio/Escenas/Cancion de derrota.ogg", 0.3);
	
	bool cambio_de_escena = ActualizarSeleccionDeOpciones(true);
	if (cambio_de_escena) {
		switch (m_indice_seleccionado) {
		case 0:
			juego.CambiarEscena(new EscenaNivel(m_partida, m_nivel));
			return;
		case 1:
			juego.CambiarEscena(new EscenaCargarNivel(m_partida));
			return;
		}
	}
	ActualizarColoresOpciones();
}

void EscenaPerdedor::Dibujar(RenderWindow &ventana) {
	ventana.draw(m_sprite_fondo_perdedor);
	ventana.draw(m_sprite_personaje_perdedor);
	ventana.draw(m_panel);
	ventana.draw(m_mensaje_perdedor);
	for (size_t i=0; i<m_opciones.size(); i++) {
		ventana.draw(m_opciones[i]);
	}
}

void EscenaPerdedor::CentrarEnPanel(Text &texto, float y) {
	FloatRect caja = texto.getLocalBounds();
	float centro_x = m_panel.getPosition().x + m_panel.getSize().x / 2.f;
	texto.setOrigin(caja.left + caja.width / 2.f, caja.top + caja.height / 2.f);
	texto.setPosition(centro_x, y);
}
