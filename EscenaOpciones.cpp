#include "EscenaOpciones.h"
#include "EscenaMenuPrincipal.h"
using namespace sf;
using namespace std;

EscenaOpciones::EscenaOpciones(bool es_ingles) : m_es_ingles(es_ingles) {
	// Constructores
	ConstructorFondoYPersonaje("Imagenes/Escenas/EscenaOpciones ", 1);
	vector<string> etiquetas;
	if (m_es_ingles) {
		etiquetas.push_back("Volume:");
		etiquetas.push_back("Language:");
		etiquetas.push_back("Save changes and exit");
	} else {
		etiquetas.push_back("Volumen:");
		etiquetas.push_back("Lenguaje:");
		etiquetas.push_back("Guardar cambios y salir");
	}
	ConstructorTextoTituloYOpciones(etiquetas);
	// Fondo
	m_sprite_fondo.setPosition(0,-150);
	// Personaje
	m_sprite_personaje.setPosition(250,675);
	m_sprite_personaje.setScale(5,5);
	// Titulo
	m_titulo.setCharacterSize(100);
	m_titulo.setOutlineThickness(5);
	m_titulo.setPosition(960-m_titulo.getLocalBounds().width/2.f,200);
	// Opciones
	for (size_t i = 0; i < m_opciones.size(); i++) {
		m_opciones[i].setCharacterSize(30);
		m_opciones[i].setOutlineThickness(2);
		m_opciones[i].setPosition(960-m_opciones[i].getLocalBounds().width/2.f,600.f + i * 100.f);
	}
	ActualizarColoresOpciones();
	// Idioma
	m_indice_idioma_seleccionado = m_es_ingles;
	m_texto_idioma.setFont(m_fuente_opciones);
	if (m_es_ingles) {
		m_texto_idioma.setString(m_opciones_idiomas[1]);
	} else {
		m_texto_idioma.setString(m_opciones_idiomas[0]);
	}
	m_texto_idioma.setFillColor(Color::White);
	m_texto_idioma.setOutlineColor(Color::Black);
	m_texto_idioma.setCharacterSize(30);
	m_texto_idioma.setOutlineThickness(2);
	m_texto_idioma.setPosition(960-m_opciones[1].getLocalBounds().width/2.f + 300,600.f + 1 * 100.f);
	// Panel
	ConstructorPanel();
	m_panel.setSize(Vector2f{400, 320});
	m_panel.setPosition(960-200, 560);
}

void EscenaOpciones::Actualizar(Juego &juego, float dt) {
	ActualizarFondoYPersonaje(dt);
	bool cambio_de_escena = ActualizarSeleccionDeOpciones(true);
	switch (m_indice_seleccionado) {
	case 0: {
		/*juego.CambiarEscena(new EscenaCargarNivel(m_partida));
		return;*/
		break;
	}
	case 1: {
		bool izquierda_ahora = Keyboard::isKeyPressed(m_izquierda);
		bool derecha_ahora = Keyboard::isKeyPressed(m_derecha);
		
		int total = m_opciones_idiomas.size();
		int direccion = 0;
		if (izquierda_ahora and !m_izquierda_presionada) direccion = -1;
		else if (derecha_ahora and !m_derecha_presionada) direccion = 1;
		
		if (direccion != 0) {
			int candidato = m_indice_idioma_seleccionado;
			for (int i = 0; i < total; i++) {
				candidato = (candidato + direccion + total) % total;
				if (EsSeleccionable(candidato)) {
					m_indice_idioma_seleccionado = candidato;
					break;
				}
			}
		}
		m_izquierda_presionada = izquierda_ahora;
		m_derecha_presionada = derecha_ahora;
		m_texto_idioma.setString(m_opciones_idiomas[m_indice_idioma_seleccionado]);
		break;
	}
	case 2: {
		if (cambio_de_escena) {
			bool es_ingles = (m_indice_idioma_seleccionado == 1);
			juego.CambiarEscena(new EscenaMenuPrincipal(es_ingles));
			return;
		}
		break;
	}
	}
	ActualizarColoresOpciones();
}

void EscenaOpciones::Dibujar(RenderWindow &ventana) {
	DibujarFondoYPersonaje(ventana);
	ventana.draw(m_panel);
	DibujarTextoTituloYOpciones(ventana);
	ventana.draw(m_texto_idioma);
}
