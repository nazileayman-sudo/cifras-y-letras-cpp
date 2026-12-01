//
// Created by aarry on 15/12/2025.
//
#include <set>
#include "infopalabra.h"
#include "diccionario.h"

using namespace std;

#ifndef BOLSALETRAS_H
#define BOLSALETRAS_H


class bolsa_letras {
  private:
    multiset<char> letras;

    /**
     * @brief metodo para la generación de "num_letras" letras aleatorias
     * @param num_letras el numero de letras a ser generados
     */
    multiset<char> GenerarLetras(int num_letras);
  public:
    /**
    * @brief Constructor por defecto. Crea una bolsa de letras vacía
    */
    bolsa_letras();

    /**
    * @brief Constructor que crea una bolsa de letras nueva en base a un maximo
    * @param num_letras numero de letras que vamos a generar
    */
    bolsa_letras(int num_letras);

    /**
     * @brief devuelve si el char introducido esta en la bolsa de letras
     * @param letra el char a ser comprobado
     */
    bool Esta(char letra);

    /**
    * @brief devuelve si la palabra introducido esta en la bolsa de letras
    * @param palabra el string a ser comprobado
    */
    bool EstaPalabra(string palabra);

    /**
     * @brief Devuelve el multiset contenido en la bolsa de letras
     */
    multiset<char> GetLetras();

    /**
    * @brief devuelve un set de info_palabra con todas las posibles soluciones con el numero de letras de la bolsa en una de las dos modalidades de juego
    * @param dicc objeto de la clase diccionario que contiene el diccionario donde buscamos las letras
    * @param modalidad char con la modalidad de juego, pudiendo ser la puntuacion decidida en base a la longitud de las palabras o su puntuacion misma
    */
    set<info_palabra> GetSoluciones(Diccionario & dicc, char modalidad);
};



#endif //BOLSALETRAS_H
