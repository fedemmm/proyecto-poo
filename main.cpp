#include "Juego.h"
#include "Nivel.h"
using namespace sf;
using namespace std;

int main(int argc, char *argv[]){
	Juego juego(new Nivel(1));
	juego.Jugar();
	return 0;
}

