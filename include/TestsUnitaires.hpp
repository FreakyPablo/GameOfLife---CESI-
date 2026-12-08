#ifndef TESTS_UNITAIRES_HPP
#define TESTS_UNITAIRES_HPP

#include <memory>
#include <string>
#include <vector>

#include "Grille.hpp"
#include "RegleEvolution.hpp"

// Tests automatiques du programme, lancés avec ./jeu --tests.
class TestsUnitaires {
public:
    // Fonction demandée par le sujet : n itérations depuis une grille, comparées à la grille attendue.
    bool verifier(const Grille& initiale, const Grille& attendue, int n, std::unique_ptr<RegleEvolution> regle) const;
    bool lancerTous() const;

private:
    // Construit une grille depuis du texte : '#' vivante, '.' morte, 'O' obstacle vivant, 'X' obstacle mort.
    Grille creerGrille(const std::vector<std::string>& lignes) const;
    bool testBloc() const;
    bool testClignotant() const;
    bool testPlaneur() const;
    bool testBordsToriques() const;
    bool testObstacles() const;
    bool testLectureInvalide() const;
};

#endif
