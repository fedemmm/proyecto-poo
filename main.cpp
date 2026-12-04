#include "Juego.h"
#include "EscenaInicio.h"
using namespace sf;
using namespace std;

int main(int argc, char *argv[]){
	Juego juego(new EscenaInicio(false));
	juego.Jugar();
	return 0;
}

