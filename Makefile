CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -g -Iinclude
LDLIBS = -lsfml-graphics -lsfml-window -lsfml-system

SOURCES = $(wildcard src/*.cpp)
OBJETS = $(SOURCES:src/%.cpp=build/%.o)
ENTETES = $(wildcard include/*.hpp)

jeu: $(OBJETS)
	$(CXX) $(OBJETS) -o $@ $(LDLIBS)

build/%.o: src/%.cpp $(ENTETES) | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build:
	mkdir -p build

tests: jeu
	./jeu --tests

clean:
	rm -rf build jeu

.PHONY: tests clean
