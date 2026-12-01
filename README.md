# Cifras y Letras – C++ Game Engine

## Overview
Cifras y Letras is a C++ implementation of the classic Spanish word-and-numbers game. The project combines dictionary-driven word validation with an algorithmic solver for the numbers round, providing a complete command-line gameplay experience. It demonstrates practical software engineering skills in modular C++ design, data processing, and algorithmic problem solving.

## Features
- **Letters mode**: generates random letter sets, validates player input, and finds valid dictionary solutions.
- **Numbers mode**: searches for exact solutions and best approximations using recursive backtracking over arithmetic operations.
- **Dictionary-based search**: loads configurable word datasets for flexible gameplay and testing.
- **Modular architecture**: separated components for dictionary handling, letter bag, word metadata, and game logic.
- **Build support**: includes Makefile/CMake configuration for reproducible builds.

## Technologies
- C++17
- Standard Template Library (`vector`, `set`, `string`)
- CMake / Make
- File I/O and command-line interfaces

## Project Structure
```text
cifras-y-letras-cpp/
├── src/            # Game logic and implementation files
├── include/        # Public headers and interfaces
├── data/           # Dictionary and letter configuration files
├── docs/           # Project documentation
├── CMakeLists.txt  # CMake build configuration
├── Makefile        # Make build configuration
├── .gitignore
└── README.md
```

## Installation
### Prerequisites
- A C++17-compatible compiler (GCC, Clang, or MSVC)
- CMake 3.16+ or Make

### Clone
```bash
git clone <repository-url>
cd cifras-y-letras-cpp
```

## Build
### With CMake
```bash
cmake -S . -B build
cmake --build build
```

### With Make
```bash
make
```

## Usage
### Letters game
```bash
./bin/juego letras data/diccionario.txt 9 L
```
Arguments:
- `letras`: game mode
- `data/diccionario.txt`: dictionary file
- `9`: number of random letters
- `L` or `P`: scoring mode (length or points)

### Numbers game
```bash
./bin/juego cifras
```

## Learning Outcomes
- Designed modular C++ components with clear interfaces and responsibilities.
- Applied recursive backtracking to constrained search problems.
- Worked with STL containers, file parsing, and command-line program design.
- Balanced correctness, readability, and algorithmic efficiency.

## Future Improvements
- Add automated unit tests for dictionary, solver, and game rules.
- Improve input validation and error reporting.
- Refactor legacy naming and modernize C++ style.
- Add CI workflow for build and test automation.

## Attribution
See [ATTRIBUTION.md](ATTRIBUTION.md) for course/student attribution notes.

## License
This project is licensed under the MIT License. See [LICENSE](LICENSE).
