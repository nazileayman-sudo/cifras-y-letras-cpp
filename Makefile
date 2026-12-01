# Directorios
HOME=.
OBJ=$(HOME)/obj
SRC=$(HOME)/src
LIB=$(HOME)/lib
INCLUDE=$(HOME)/include
BIN=$(HOME)/bin
CXX_STANDARD=-std=c++11

# Compilación de ejecutable principal
all: $(BIN)/Juego

# Ejecutable principal
$(BIN)/Juego: $(OBJ)/main.o $(OBJ)/juegos.o \
              $(LIB)/libBolsaLetras.a \
              $(LIB)/libDiccionario.a \
              $(LIB)/libInfoPalabra.a \
              $(LIB)/libLetras.a
	@echo ""
	@echo "Creando ejecutable Juego..."
	@echo ""
	g++ $(CXX_STANDARD) -o $(BIN)/Juego \
	    $(OBJ)/main.o $(OBJ)/juegos.o -L$(LIB) \
	    -lBolsaLetras -lDiccionario -lInfoPalabra -lLetras

# Reglas para compilar objetos del src
$(OBJ)/main.o: $(SRC)/main.cpp \
               $(INCLUDE)/juegos.h \
               $(INCLUDE)/bolsaletras.h \
               $(INCLUDE)/diccionario.h \
               $(INCLUDE)/infopalabra.h \
               $(INCLUDE)/letras.h
	@echo ""
	@echo "Creando main.o"
	@echo ""
	g++ $(CXX_STANDARD) -c -o $(OBJ)/main.o $(SRC)/main.cpp -I$(INCLUDE)

$(OBJ)/juegos.o: $(SRC)/juegos.cpp $(INCLUDE)/juegos.h \
                 $(INCLUDE)/bolsaletras.h $(INCLUDE)/diccionario.h
	@echo ""
	@echo "Creando juegos.o"
	@echo ""
	g++ $(CXX_STANDARD) -c -o $(OBJ)/juegos.o $(SRC)/juegos.cpp -I$(INCLUDE)

# Bibliotecas
$(LIB)/libBolsaLetras.a: $(OBJ)/bolsaletras.o
	@echo ""
	@echo "Creando biblioteca libBolsaLetras.a"
	@echo ""
	ar rvs $(LIB)/libBolsaLetras.a $(OBJ)/bolsaletras.o

$(LIB)/libDiccionario.a: $(OBJ)/dictionario.o
	@echo ""
	@echo "Creando biblioteca libDiccionario.a"
	@echo ""
	ar rvs $(LIB)/libDiccionario.a $(OBJ)/dictionario.o

$(LIB)/libInfoPalabra.a: $(OBJ)/infopalabra.o
	@echo ""
	@echo "Creando biblioteca libInfoPalabra.a"
	@echo ""
	ar rvs $(LIB)/libInfoPalabra.a $(OBJ)/infopalabra.o

$(LIB)/libLetras.a: $(OBJ)/letras.o
	@echo ""
	@echo "Creando biblioteca libLetras.a"
	@echo ""
	ar rvs $(LIB)/libLetras.a $(OBJ)/letras.o

# Objetos de bibliotecas
$(OBJ)/bolsaletras.o: $(SRC)/bolsaletras.cpp $(INCLUDE)/bolsaletras.h
	@echo ""
	@echo "Creando bolsaletras.o"
	@echo ""
	g++ $(CXX_STANDARD) -c -o $(OBJ)/bolsaletras.o $(SRC)/bolsaletras.cpp -I$(INCLUDE)

$(OBJ)/dictionario.o: $(SRC)/dictionario.cpp $(INCLUDE)/diccionario.h
	@echo ""
	@echo "Creando dictionario.o"
	@echo ""
	g++ $(CXX_STANDARD) -c -o $(OBJ)/dictionario.o $(SRC)/dictionario.cpp -I$(INCLUDE)

$(OBJ)/infopalabra.o: $(SRC)/infopalabra.cpp $(INCLUDE)/infopalabra.h
	@echo ""
	@echo "Creando infopalabra.o"
	@echo ""
	g++ $(CXX_STANDARD) -c -o $(OBJ)/infopalabra.o $(SRC)/infopalabra.cpp -I$(INCLUDE)

$(OBJ)/letras.o: $(SRC)/letras.cpp $(INCLUDE)/letras.h
	@echo ""
	@echo "Creando letras.o"
	@echo ""
	g++ $(CXX_STANDARD) -c -o $(OBJ)/letras.o $(SRC)/letras.cpp -I$(INCLUDE)

# Limpieza
clean: clean-obj clean-lib
	@echo ""
	@echo "Limpieza completada"
	@echo ""

clean-obj:
	@echo ""
	@echo "Eliminando objetos..."
	@echo ""
	-rm -f $(OBJ)/*.o

clean-lib:
	@echo ""
	@echo "Eliminando bibliotecas..."
	@echo ""
	-rm -f $(LIB)/*.a

mr.proper: clean
	@echo ""
	@echo "Eliminando ejecutables..."
	@echo ""
	-rm -f $(BIN)/*
