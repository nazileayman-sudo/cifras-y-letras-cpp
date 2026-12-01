//
// Created by aarry on 07/12/2025.
//

#include "infopalabra.h"

info_palabra::info_palabra() {}

/**
* @brief Constructor. Crea una palabra y le asigna su puntuación
* @param palabra La palabra a crear
* @param puntuaciones Objeto letras con la información sobre cada letra y su puntuación correspondiente
*/
info_palabra::info_palabra(string palabra, Letras & puntos) {
  this->palabra = palabra;
  this->puntos = CalculoPuntos(puntos);
}

/**
* @brief Calcula los puntos correspondientes a una palabra
* @param puntuaciones Objeto letras con la información sobre cada letra y su puntuación correspondiente
*/
int info_palabra::CalculoPuntos(Letras & puntuaciones) {
  int puntuacion=0;

  for (int i = 0; i < palabra.size(); i++) {
    puntuacion += puntuaciones.GetPuntos(palabra[i]);
  }

  return puntuacion;
}

const string info_palabra::GetPalabra() {
  return palabra;
}

/**
 * @brief Getter de los puntos
 */
const int info_palabra::GetPuntos() {
  int puntosVerdaderos = (palabra.size()>0)?puntos:0;
  return puntosVerdaderos;
}


/**
 * @brief Comparador de dos palabras
 * @param info_p2 La palabra con la cual comparamos
 */
bool info_palabra::operator<(const info_palabra & info_p2) const {
  return (this->puntos <=  info_p2.puntos) && (this->palabra != info_p2.palabra);
}

