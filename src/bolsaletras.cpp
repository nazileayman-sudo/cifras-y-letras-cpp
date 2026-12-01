//
// Created by aarry on 15/12/2025.
//

#include <random>
#include "bolsaletras.h"

using namespace std;

/**
* @brief Constructor por defecto. Crea una bolsa de letras vacía
*/
bolsa_letras::bolsa_letras(){};

/**
* @brief Constructor que crea una bolsa de letras nueva en base a un maximo
* @param num_letras numero de letras que vamos a generar
*/
bolsa_letras::bolsa_letras(int num_letras){
    letras = GenerarLetras(num_letras);
};


/**
 * @brief metodo para la generación de "num_letras" letras aleatorias
 * @param num_letras el numero de letras a ser generados
 */
multiset<char> bolsa_letras::GenerarLetras(int num_letras)
{
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist('a', 'z');

    multiset<char> letras;

    for (int i = 0; i < num_letras; ++i)
        letras.insert((char)(dist(gen)));

    return letras;
}


/**
* @brief devuelve si la palabra introducido esta en la bolsa de letras
* @param palabra el string a ser comprobado
*/
bool bolsa_letras::EstaPalabra(string palabra) {
    bool va_bien = true;
    map<char, int> usadas;

    for (char letra : palabra) {
        usadas[letra]++;

        if (letras.count(letra) < usadas[letra]) {
            va_bien = false;
        }
    }

    return va_bien;
}


/**
 * @brief devuelve si el char introducido esta en la bolsa de letras
 * @param letra el char a ser comprobado
 */
bool bolsa_letras::Esta(char letra){
  auto encontrado = letras.find(letra);
  return encontrado != letras.end();
}

/**
 * @brief Devuelve el multiset contenido en la bolsa de letras
 */
multiset<char>  bolsa_letras::GetLetras(){
  return letras;
}

/**
* @brief devuelve un set de info_palabra con todas las posibles soluciones con el numero de letras de la bolsa en una de las dos modalidades de juego
* @param dicc objeto de la clase diccionario que contiene el diccionario donde buscamos las letras
* @param modalidad char con la modalidad de juego, pudiendo ser la puntuacion decidida en base a la longitud de las palabras o su puntuacion misma
*/
set<info_palabra> bolsa_letras::GetSoluciones(Diccionario & dicc, char modalidad) {
    set<info_palabra> soluciones;
    string mezcla_de_letras, temp;
    int max_puntos = 0;

    for (auto i = letras.begin(); i != letras.end(); ++i) {
        mezcla_de_letras += *i;
    }

    int size = mezcla_de_letras.size();

    // Para cada palabra, ejecutar 2^size veces
    for (int bin = 0; bin < (1 << size); ++bin) {
        for (int i = 0; i < size; ++i) {
            if (bin & (1 << i)) {
                temp += mezcla_de_letras[i];
            }
        }

        list<info_palabra> posiblesSoluciones = dicc.GetPalabras(temp);
        if (!posiblesSoluciones.empty()) {
            for (auto posibleSolucion : posiblesSoluciones) {
                int puntos = (modalidad == 'p')?posibleSolucion.GetPuntos():posibleSolucion.GetPalabra().size();
                if (max_puntos < puntos) {
                    max_puntos = puntos;
                    soluciones.clear();
                    soluciones.insert(posibleSolucion);
                }
                else if (max_puntos == puntos) {
                    soluciones.insert(posibleSolucion);
                }
            }
        }
        temp.clear();
    }

    return soluciones;
}
