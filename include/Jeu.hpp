#ifndef JEU_HPP
#define JEU_HPP

#include <memory>

#include "Grille.hpp"
#include "RegleEvolution.hpp"

class Jeu {
public:
    Jeu(const Grille& grilleInitiale, std::unique_ptr<RegleEvolution> regle, int iterationMax);
    bool iterer();
    bool estTermine() const;
    const Grille& getGrille() const;
    int getIteration() const;
    const RegleEvolution& getRegle() const;
    void setRegle(std::unique_ptr<RegleEvolution> nouvelleRegle);
    Grille& modifierGrille();

private:
    void calculerGenerationSuivante();

    Grille grilleCourante;
    Grille grilleSuivante;
    std::unique_ptr<RegleEvolution> regle;
    int iteration;
    int iterationMax;
    bool stable;
};

#endif
