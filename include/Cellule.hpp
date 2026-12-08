#ifndef CELLULE_HPP
#define CELLULE_HPP

#include "EtatCellule.hpp"

// Une case de la grille. Elle ne stocke qu'un pointeur vers son état et lui délègue
// toutes les questions (est-elle vivante ? modifiable ?).
class Cellule {
public:
    Cellule();
    bool estVivante() const;
    bool estModifiable() const;
    const EtatCellule& getEtat() const;
    void setEtat(const EtatCellule& nouvelEtat);

private:
    // Pointeur non propriétaire vers un état partagé : il ne faut jamais faire de delete dessus.
    const EtatCellule* etat;
};

#endif
