//
// Created by aarry on 05/12/2025.
//

#include <cmath>
#include <algorithm>
#include <fstream>
#include <map>
#include <string>
#include <vector>
#include <list>

#include "infopalabra.h"

using namespace std;


#ifndef DICCIONARIO_H
#define DICCIONARIO_H


/**
 * @file diccionario.h
 * @brief Implementación de un Diccionario que almacena palabras y las letras que la conforman en orden
 */
class Diccionario{
private:
    /**
     * multimap que contiene las palabras y las letras que las conforman
     */
    multimap<string,info_palabra> diccionario;

    /**
     * Puntuaciones de las letras
     */
    Letras puntuaciones;

public:
    /**
    * @brief Constructor por defecto. Crea un diccionario vacío
    */
    Diccionario();

    /**
     * @brief constructor crea un diccionario nuevo en base a valores de un fichero
     * @param archivo fichero desde donde se toman los datos
     */
    Diccionario(const char * archivo);

    /**
     * @brief lee los datos de un objeto "Diccionario" desde un flujo de texto.
     * @param fi flujo desde el que pasa el contenido de un fichero de texto
     * @param dicc objeto a leer los datos del flujo
     */
    friend istream & operator>>(istream & fi, Diccionario & dicc);

    /**
     * @brief Introduce los datos de un objeto "Diccionario" a un flujo de texto.
     * @param fo flujo en el que se introduce el contenido del objeto
     * @param dicc objeto del que se recogen los datos
     */
    friend ostream & operator<<(ostream & fo, Diccionario & dicc);

    /**
     * @brief Da un vector con las palabras del diccionario con una longitud dada.
     * @param longitud la longitud de las palabras a devolver
     */
    vector<string> PalabrasLongitud(int longitud);

    /**
    * @brief Getter del InfoPalabra de una palabra dada
    * @param busqueda clave a buscar
    */
    info_palabra GetInfoPalabra(string busqueda);

    /**
    * @brief Getter de una lista de InfoPalabra para una clave dada
    * @param busqueda clave a buscar
    */
    list<info_palabra> GetPalabras(string busqueda);

    /**
     * @brief Devuelve un bool indicando si existe la palabra dada en el diccionario
     * @param palabra la palabra a buscar
     */
    bool Esta(string palabra);

private:
    /**
    * @brief Método que crea un fichero con las puntuaciones de cada letra en base a un objeto Diccionario
    * @param archivo fichero donde escribir la tabla
    * @param fi flujo de fichero donde están guardados las palabras
    */
    void EscribeTabla(ifstream &fi, const char * archivo);
};



#endif //DICCIONARIO_H
