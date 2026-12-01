//
// Created by aarry on 05/12/2025.
//

#include "letras.h"

/**
* @brief Constructor por defecto. Crea un diccionario vacío
*/
Letras::Letras() {}

/**
* @brief constructor crea un objeto Letras nuevo en base a los valores de un fichero
* @param archivo fichero desde donde se toman los datos
*/
Letras::Letras(const char * archivo){
    RecuperaDatosDeFichero(archivo);
}


/**
* @brief Metodo para obtener la puntuación de una letra
*/
const int Letras::GetPuntos(char letra){
    return letras[letra];
}

/**
* @brief Metodo auxiliar para obtener datos de fichero
* @param nombre del archivo fichero desde donde se toman los datos
*/
void Letras::RecuperaDatosDeFichero( const char * nombre){
    //comprobar apertura de archivo
    ifstream fi (nombre);

    char letra;
    int puntos;

    if (!fi) {
        cerr << "Error: no puede abrirse el fichero " << nombre << endl;
        exit (1);
    }

    string dato;

    // Saltamos la primera y segunda línea con la información de cada columna
    getline(fi, dato);

    // Introducimos los datos
    while (fi >> letra >> puntos) {
        letras[letra] = puntos;
    }
}