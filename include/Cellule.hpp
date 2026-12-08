#ifndef CELLULE_HPP
#define CELLULE_HPP

#include "EtatCellule.hpp"

class Cellule {
public:
    Cellule();
    bool estVivante() const;
    bool estModifiable() const;
    const EtatCellule& getEtat() const;
    void setEtat(const EtatCellule& nouvelEtat);

private:
    const EtatCellule* etat;
};

#endif
