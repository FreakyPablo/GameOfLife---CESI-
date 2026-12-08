#ifndef REGLE_CONWAY_HPP
#define REGLE_CONWAY_HPP

#include "RegleEvolution.hpp"

class RegleConway : public RegleEvolution {
public:
    const EtatCellule& calculerEtat(const EtatCellule& etatActuel, int nbVoisines) const override;
    std::string getNom() const override;
};

#endif
