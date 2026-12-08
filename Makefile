# Compilateur et options : C++17, avertissements, dossier des en-têtes.
CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude
# Bibliothèques SFML utilisées par l'interface graphique.
LDLIBS = -lsfml-graphics -lsfml-window -lsfml-system

# Tous les .cpp de src/ ; chacun donne un fichier objet .o dans build/.
SOURCES = $(wildcard src/*.cpp)
OBJETS = $(SOURCES:src/%.cpp=build/%.o)
ENTETES = $(wildcard include/*.hpp)

# Édition de liens : assemble les .o en un exécutable « jeu ».
jeu: $(OBJETS)
	$(CXX) $(OBJETS) -o $@ $(LDLIBS)

# Compile un .cpp en .o ; recompile aussi quand un en-tête change.
build/%.o: src/%.cpp $(ENTETES) | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build:
	mkdir -p build

# make tests : compile puis lance les tests unitaires.
tests: jeu
	./jeu --tests

# make clean : supprime les fichiers générés.
clean:
	rm -rf build jeu

.PHONY: tests clean
