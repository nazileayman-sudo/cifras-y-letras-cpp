# Cifras y Letras (C++)

This is a command-line version of the Spanish game *Cifras y Letras*, written in C++. I built it as a C++ project to practice classes, STL containers, file parsing and backtracking.

The game has two parts:

- **Letras**: the player gets a set of letters and has to form the longest valid word from a dictionary.
- **Cifras**: the player gets six numbers and a target, and the program searches for an exact or closest result using arithmetic operations.

## Build

You need a C++17 compiler and either CMake or Make.

With CMake:

```bash
cmake -S . -B build
cmake --build build
```

With Make:

```bash
mkdir -p bin obj lib
make
```

## Run

With the CMake build:

```bash
./build/P_Final letras data/diccionario.txt 9 L
./build/P_Final cifras
```

With the Make build:

```bash
./bin/Juego letras data/diccionario.txt 9 L
./bin/Juego cifras
```

The arguments are the game mode, the dictionary file, the number of letters and the scoring mode (`L` for length, `P` for points).

## Notes

The dictionary files in `data/` are sample word lists. The numbers solver uses recursive backtracking, so it can be slow on large inputs.

## Contributors

This project was developed collaboratively by:

- Ayman Nazile El Atifi
- Aaron Bazley Rysdale
- Maria Alejandra Aranda Zúñiga
- Fabio Pugliese Villegas

Work was divided among team members and later integrated into the final project.

## License

MIT — see [LICENSE](LICENSE).
