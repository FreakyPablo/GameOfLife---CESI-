#ifndef REGLE_EVOLUTION_HPP
#define REGLE_EVOLUTION_HPP

#include <string>

#include "EtatCellule.hpp"

class RegleEvolution {
public:
    virtual ~RegleEvolution();
    virtual const EtatCellule& calculerEtat(const EtatCellule& etatActuel, int nbVoisines) const = 0;
    virtual std::string getNom() const = 0;
};

#endif
