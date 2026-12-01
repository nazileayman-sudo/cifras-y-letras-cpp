
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <cctype> // para el ischar()
#include <random>
#include <set>

#include "diccionario.h"
#include "bolsaletras.h"
#include "juegos.h"


using namespace std;

int main(int argc, char * argv[]) {
    cout << "Juego letras\n";
    juego_letras(argc, argv);

    cout << endl << endl;

    cout << "Juego cifras\n";
    juego_cifras();
    return 0;
}
