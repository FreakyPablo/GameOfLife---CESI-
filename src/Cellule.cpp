#include "Cellule.hpp"
#include "EtatMort.hpp"

Cellule::Cellule() : etat(&EtatMort::instance()) {
}

bool Cellule::estVivante() const {
    return etat->estVivante();
}

bool Cellule::estModifiable() const {
    return etat->estModifiable();
}

const EtatCellule& Cellule::getEtat() const {
    return *etat;
}

void Cellule::setEtat(const EtatCellule& nouvelEtat) {
    etat = &nouvelEtat;
}
