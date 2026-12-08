#ifndef REGLE_CONWAY_HPP
#define REGLE_CONWAY_HPP

#include "RegleEvolution.hpp"

// Règle classique de Conway, notée B3/S23 : naissance avec 3 voisines, survie avec 2 ou 3.
class RegleConway : public RegleEvolution {
public:
    const EtatCellule& calculerEtat(const EtatCellule& etatActuel, int nbVoisines) const override;
    std::string getNom() const override;
};

#endif
