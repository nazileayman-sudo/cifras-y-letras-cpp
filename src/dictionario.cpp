//
// Created by aarry on 05/12/2025.
//

#include "diccionario.h"


using namespace std;




// FUNCIONES AUXILIARES


// función para el calculo de puntos
// cuando menos apariciones tenga la letra, mayor será su puntuación
// sean n y total_apariciones dos enteros, f(n) = -n/(total_apariciones/26) * 7 + 7
// siendo 7 la mayor puntuación posible
int CalculaPuntos (int n, int total) {
  return log(total/n);
}







/**
* @brief Constructor por defecto. Crea un diccionario vacío
*/
Diccionario::Diccionario() {}

/**
 * @brief constructor crea un diccionario nuevo en base a valores de un fichero
 * @param archivo fichero desde donde se toman los datos
 */
Diccionario::Diccionario(const char * archivo) {

  //comprobar apertura de archivo
  ifstream fi (archivo);
  if (!fi) {
    cerr << "Error: no puede abrirse el fichero " << archivo << endl;
    exit (1);
  }

  // creamos un archivo con las puntuaciones

  EscribeTabla(fi, "letras.txt");
  puntuaciones = Letras("letras.txt");


  fi >> *this;
  fi.close();
}

/**
 * @brief lee los datos de un objeto "Diccionario" desde un flujo de texto.
 * @param in flujo desde el que pasa el contenido de un fichero de texto
 * @param dicc objeto a leer los datos del flujo
 */
istream & operator>>(istream & fi, Diccionario & dicc) {
  fi.clear();
  fi.seekg (0);

  string palabra;
  string palabra_sortd;

  while(getline(fi, palabra)) {	// Lectura palabra
    palabra_sortd = palabra;
    sort(palabra_sortd.begin(), palabra_sortd.end()); // El sort de algorithm es O(n log(n))

    info_palabra pal(palabra, dicc.puntuaciones);
    dicc.diccionario.insert({palabra_sortd, pal}); // NOTE: Implementar .insert(string, palabra) a Diccionario
  }

  return fi;
}

/**
 * @brief Introduce los datos de un objeto "Diccionario" a un flujo de texto.
 * @param fo flujo en el que se introduce el contenido del objeto
 * @param dicc objeto del que se recogen los datos
 */
ostream & operator<<(ostream & fo, Diccionario & dicc) {
  for (auto it = dicc.diccionario.begin(); it != dicc.diccionario.end(); ++it) {
    fo << it->first << " // " << it->second.GetPalabra() << endl;
  }

  return fo;
}

/**
 * @brief Da un vector con las palabras del diccionario con una longitud dada.
 * @param longitud la longitud de las palabras a devolver
 */
vector<string> Diccionario::PalabrasLongitud(int longitud) {
    vector<string> result;

    for (auto it = diccionario.begin(); it != diccionario.end(); it++) {
      if (it->second.GetPalabra().size() == longitud)
        result.push_back(it->second.GetPalabra());
    }

    return result;
}

/**
 * @brief Getter del InfoPalabra de una palabra dada
 * @param busqueda clave a buscar
 */
info_palabra Diccionario::GetInfoPalabra(string busqueda) {
  string p = busqueda;
  sort(busqueda.begin(), busqueda.end());
  auto palabras = diccionario.equal_range(busqueda);
  info_palabra result;
  for (auto it = palabras.first; it != palabras.second; ++it) {
    if (it->second.GetPalabra() == p) {
       result = it->second;

    }
  }
  return result;
}

/**
 * @brief Devuelve un bool indicando si existe la palabra dada en el diccionario
 * @param palabra la palabra a buscar
 */
bool Diccionario::Esta(string palabra) {
  for (int i = 0; i < palabra.size(); i++) {
    palabra[i] = tolower(palabra[i]);
  }
  string p = palabra;
  sort(palabra.begin(), palabra.end());
  bool result = false;
  auto palabras = diccionario.equal_range(palabra);

  for (auto it = palabras.first; it != palabras.second && !result; ++it) {
    if (it->second.GetPalabra() == p)
      result = true;
  }

  return result;
}

/**
* @brief Getter de una lista de InfoPalabra para una clave dada
* @param busqueda clave a buscar
*/
list<info_palabra> Diccionario::GetPalabras(string busqueda) {
  for (int i = 0; i < busqueda.size(); i++) {
    busqueda[i] = tolower(busqueda[i]);
  }
  sort(busqueda.begin(), busqueda.end());

  list<info_palabra> result;

  auto palabras = diccionario.equal_range(busqueda);
  for (auto it = palabras.first; it != palabras.second; ++it) {
      result.push_back(it->second);
    }

  return result;
}


/**
* @brief Método que crea un fichero con las puntuaciones de cada letra en base a un objeto Diccionario
* @param fi
* @param archivo fichero donde escribir la tabla
*/
void Diccionario::EscribeTabla(ifstream &fi, const char * archivo) {
  // abrimos el fichero
  ofstream fo (archivo);
  map<char, int> abecedario;
  int total_apariciones = 0;

  if (!fo) {
    cerr << "Error: no pudo crearse " << archivo << endl;
    exit (1);
  }

  fo << "Letra Puntos \n";

  string palabra;

  while(getline(fi, palabra)) {
    for (int i = 0; i < palabra.size(); i++) {
      total_apariciones++;
      abecedario.insert({palabra[i],abecedario[palabra[i]]++});
    }
  }

  for (auto it = abecedario.begin(); it != abecedario.end(); it++) {
    int puntos = CalculaPuntos(it->second, total_apariciones);
    fo << it->first << " " << puntos << endl;
  }

 /* auto it_ant = diccionario.begin();
  for (auto it = diccionario.begin(); it != diccionario.end(); ++it) {

    if (it->first != (it_ant)->first) {
      for (int i = 0; i < it->first.size(); i++) {
        abecedario.insert({it->first[i],abecedario[it->first[i]]++});
      }
    }
    it_ant = it;
  }
*/

  fo.close();
}







