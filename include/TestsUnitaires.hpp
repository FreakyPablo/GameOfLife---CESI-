#ifndef TESTS_UNITAIRES_HPP
#define TESTS_UNITAIRES_HPP

#include <memory>
#include <string>
#include <vector>

#include "Grille.hpp"
#include "RegleEvolution.hpp"

class TestsUnitaires {
public:
    bool verifier(const Grille& initiale, const Grille& attendue, int n, std::unique_ptr<RegleEvolution> regle) const;
    bool lancerTous() const;

private:
    Grille creerGrille(const std::vector<std::string>& lignes) const;
    bool testBloc() const;
    bool testClignotant() const;
    bool testPlaneur() const;
    bool testBordsToriques() const;
    bool testObstacles() const;
    bool testLectureInvalide() const;
};

#endif
