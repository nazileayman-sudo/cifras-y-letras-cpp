//
// Created by aarry on 05/12/2025.
//

#include <map>
#include <iostream>
#include <fstream>

using namespace std;

#ifndef LETRAS_H
#define LETRAS_H



class Letras {
private:
    /**
    * map cada letra y su valor en puntos
    */
    map<char, int> letras;


public:
    /**
    * @brief Constructor por defecto. Crea un diccionario vacío
    */
    Letras();

    /**
    * @brief Constructor crea un objeto Letras nuevo en base a los valores de un fichero
    * @param archivo fichero desde donde se toman los datos
    */
    Letras(const char * archivo);

    /**
    * @brief Método para obtener la puntuación de una letra
    */
    const int GetPuntos(char letra);

private:
    /**
    * @brief Método auxiliar para obtener datos de fichero
    * @param nombre del archivo fichero desde donde se toman los datos
    */
    void RecuperaDatosDeFichero( const char * nombre);
};



#endif //LETRAS_H
