//
//

#include "juegos.h"

using namespace std;

int juego_letras(int argc, char *argv[]) {
    if (argc!=4) {
        cout<<"Los parametros son:"<<endl;
        cout<<"1.- El fichero con las palabras\n";
        cout<<"2.- Número de letras aleatorias a generar\n";
        cout<<"3.- Modalidad de juego (L/P)\n";
        return 1;
    }

    char modalidad = argv[3][0];

    tolower(modalidad);
    if (modalidad != 'l' && modalidad != 'p') {
        cout << "El modo de juego debe ser 'p' o 'l', intente de nuevo" << endl;
        return 1;
    }


    // generación de las letras aleatorias
    bolsa_letras letras(atoi(argv[2]));

    cout << "\nLas letras son: ";

    for (char letra : letras.GetLetras()) {
        cout << letra << " ";
    }

    const char * f = argv[1];


    cout<<"\nCargando diccionario...."<<endl;
    Diccionario D(f);
    cout<<"Leido el diccionario..."<<endl;

    bool valida;

    do {
        cout << "Escribe tu solucion:\n\n";
        string solucionJugador;
        cin >> solucionJugador;

        valida = letras.EstaPalabra(solucionJugador);

        if (valida) {
            info_palabra informacion = D.GetInfoPalabra(solucionJugador);
            int puntuacion = (modalidad == 'p')?informacion.GetPuntos():informacion.GetPalabra().size();
            cout << informacion.GetPalabra() << " " << puntuacion << endl << endl;
        }
        else {
            cout << "No es una palabra valida\n";
        }
    }while (!valida);

    set<info_palabra> soluciones = letras.GetSoluciones(D, modalidad);

    for (auto solucion : soluciones) {
        int puntSolucion = (modalidad == 'p')?solucion.GetPuntos():solucion.GetPalabra().size();
        cout << solucion.GetPalabra() << " " << puntSolucion << endl;
    }

    return 0;
}



// Realiza una operacion entre dos numeros
bool realizarOperacion(int a, int b, char op, int &resultado) {
    bool valido = false;

    if (op == '+') {
        resultado = a + b;
        valido = true;
    } else if (op == '-') {
        if (a >= b) {
            resultado = a - b;
            valido = true;
        }
    } else if (op == '*') {
        resultado = a * b;
        valido = true;
    } else if (op == '/') {
        if (b != 0 && a % b == 0) {
            resultado = a / b;
            valido = true;
        }
    }

    return valido;
}

// Busqueda recursiva de la solucion
bool buscarSolucion(vector<int> &numeros, int objetivo, vector<string> &pasos) {
    bool encontrado = false;

    if (numeros.size() == 1) {
        if (numeros[0] == objetivo) {
            encontrado = true;
        }
    } else {
        // Probar todas las combinaciones de pares
        for (int i = 0; i < numeros.size() && !encontrado; i++) {
            for (int j = i + 1; j < numeros.size() && !encontrado; j++) {
                int a = numeros[i];
                int b = numeros[j];

                // Probar las 4 operaciones
                char operaciones[] = {'+', '-', '*', '/'};
                for (int k = 0; k < 4 && !encontrado; k++) {
                    char op = operaciones[k];
                    int resultado;

                    if (realizarOperacion(a, b, op, resultado)) {
                        // Crear nuevo vector sin los dos numeros usados
                        vector<int> nuevoVector;
                        for (int m = 0; m < numeros.size(); m++) {
                            if (m != i && m != j) {
                                nuevoVector.push_back(numeros[m]);
                            }
                        }

                        // Agregar el resultado de la operacion
                        nuevoVector.push_back(resultado);

                        // Construir la expresion directamente
                        string nuevaExpr = to_string(a) + " " + op + " " + to_string(b) + " = " + to_string(resultado);
                        pasos.push_back(nuevaExpr);

                        if (buscarSolucion(nuevoVector, objetivo, pasos)) {
                            encontrado = true;
                        } else {
                            pasos.pop_back(); // Backtrack
                        }
                    }

                    // Probar operacion inversa para resta y division
                    if (!encontrado && (op == '-' || op == '/')) {
                        if (realizarOperacion(b, a, op, resultado)) {
                            vector<int> nuevoVector;
                            for (int m = 0; m < numeros.size(); m++) {
                                if (m != i && m != j) {
                                    nuevoVector.push_back(numeros[m]);
                                }
                            }

                            nuevoVector.push_back(resultado);

                            string nuevaExpr = to_string(b) + " " + op + " " + to_string(a) + " = " + to_string(resultado);
                            pasos.push_back(nuevaExpr);

                            if (buscarSolucion(nuevoVector, objetivo, pasos)) {
                                encontrado = true;
                            } else {
                                pasos.pop_back();
                            }
                        }
                    }
                }
            }
        }
    }

    return encontrado;
}

// Busqueda de la mejor aproximacion
void buscarMejorAproximacion(vector<int> &numeros, int objetivo,
                             int &mejorDist, vector<string> &mejoresPasos,
                             vector<string> &pasosActuales) {
    // Verificar si algun numero actual es mejor aproximacion
    for (auto num : numeros) {
        int dist = abs(num - objetivo);
        if (dist < mejorDist) {
            mejorDist = dist;
            mejoresPasos = pasosActuales;
        }
    }

    if (numeros.size() > 1) {
        // Probar combinaciones
        for (int i = 0; i < numeros.size(); i++) {
            for (int j = i + 1; j < numeros.size(); j++) {
                int a = numeros[i];
                int b = numeros[j];

                char operaciones[] = {'+', '-', '*', '/'};
                for (int k = 0; k < 4; k++) {
                    char op = operaciones[k];
                    int resultado;

                    if (realizarOperacion(a, b, op, resultado)) {
                        vector<int> nuevoVector;
                        for (int m = 0; m < numeros.size(); m++) {
                            if (m != i && m != j) {
                                nuevoVector.push_back(numeros[m]);
                            }
                        }

                        nuevoVector.push_back(resultado);

                        string nuevaExpr = to_string(a) + " " + op + " " + to_string(b) + " = " + to_string(resultado);
                        pasosActuales.push_back(nuevaExpr);

                        buscarMejorAproximacion(nuevoVector, objetivo, mejorDist, mejoresPasos, pasosActuales);

                        pasosActuales.pop_back();
                    }

                    if (op == '-' || op == '/') {
                        if (realizarOperacion(b, a, op, resultado)) {
                            vector<int> nuevoVector;
                            for (int m = 0; m < numeros.size(); m++) {
                                if (m != i && m != j) {
                                    nuevoVector.push_back(numeros[m]);
                                }
                            }

                            nuevoVector.push_back(resultado);

                            string nuevaExpr = to_string(b) + " " + op + " " + to_string(a) + " = " + to_string(resultado);
                            pasosActuales.push_back(nuevaExpr);

                            buscarMejorAproximacion(nuevoVector, objetivo, mejorDist, mejoresPasos, pasosActuales);

                            pasosActuales.pop_back();
                        }
                    }
                }
            }
        }
    }
}

int juego_cifras() {
    srand(time(NULL));
    vector<int> conjuntoValido = {1,2,3,4,5,6,7,8,9,10,25,50,75,100};
    vector<int> conjuntoGenerado;

    for (int i = 0; i < 6; i++) {
        int randInt = rand() % conjuntoValido.size();
        conjuntoGenerado.push_back(conjuntoValido[randInt]);
    }

    int objetivo;
    do {
        objetivo = rand() % 1000;
    } while (objetivo < 100);

    cout << "Numeros disponibles: ";
    for (int i = 0; i < conjuntoGenerado.size(); i++) {
        cout << conjuntoGenerado[i] << " ";
    }
    cout << endl;
    cout << "Objetivo: " << objetivo << endl << endl;

    // Intentar encontrar solucion exacta
    vector<string> pasos;
    if (buscarSolucion(conjuntoGenerado, objetivo, pasos)) {
        cout << "Solucion exacta encontrada!" << endl;
        for (string paso : pasos) {
            cout << paso << endl;
        }
    } else {
        cout << "No hay solucion exacta. Buscando mejor aproximacion..." << endl;

        // Buscar mejor aproximacion
        int mejorDist = INT_MAX;
        vector<string> mejoresPasos;
        vector<string> pasosActuales;

        buscarMejorAproximacion(conjuntoGenerado, objetivo, mejorDist, mejoresPasos, pasosActuales);

        if (!mejoresPasos.empty()) {
            cout << "Mejor aproximacion (diferencia de " << mejorDist << "):" << endl;
            for (string paso : mejoresPasos) {
                cout << paso << endl;
            }
        } else {
            cout << "No se encontro ninguna aproximacion." << endl;
        }
    }

    return 0;
}
