//
// Created by aarry on 07/12/2025.
//

#include <string>
#include "letras.h"

using namespace std;

#ifndef PALABRA_H
#define PALABRA_H


/**
 * @file infopalabra.h
 * @brief Implementación de un objeto "info_palabra" que almacena palabras y sus puntuaciones
 */
class info_palabra {
private:
    /**
    * string que contiene una palabra
    */
    string palabra;

    /**
    * int que contiene la puntuación de una palabra
    */
    int puntos;
public:
    /**
    * @brief Constructor por defecto. Crea un objeto vacío
    */
    info_palabra();


    /**
    * @brief Constructor. Crea una palabra y le asigna su puntuación
    * @param palabra La palabra a crear
    * @param puntuaciones Objeto letras con la información sobre cada letra y su puntuación correspondiente
    */
    info_palabra(string palabra, Letras & puntuaciones);

    /**
    * @brief calcula los puntos correspondientes a una palabra
    * @param puntuaciones Objeto letras con la información sobre cada letra y su puntuación correspondiente
    */
    int CalculoPuntos(Letras & puntuaciones);

    /**
     * @brief Getter de la palabra
     */
    const string GetPalabra();

    /**
     * @brief Getter de los puntos
     *
     */
    const int GetPuntos();

    /**
     * @brief Comparador de dos palabras
     * @param info_p2 La palabra con la cual comparamos
     */
    bool operator<(const info_palabra & info_p2) const;

};



#endif //PALABRA_H
