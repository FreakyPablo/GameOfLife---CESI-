#include "Cellule.hpp"
#include "EtatMort.hpp"

// Une cellule neuve est morte.
Cellule::Cellule() : etat(&EtatMort::instance()) {
}

// Délégation à l'état : le polymorphisme choisit la version d'EtatVivant, d'EtatMort, etc.
bool Cellule::estVivante() const {
    return etat->estVivante();
}

// Délégation à l'état : faux pour un obstacle.
bool Cellule::estModifiable() const {
    return etat->estModifiable();
}

const EtatCellule& Cellule::getEtat() const {
    return *etat;
}

// Changer d'état revient à changer de pointeur : aucune allocation, aucune copie.
void Cellule::setEtat(const EtatCellule& nouvelEtat) {
    etat = &nouvelEtat;
}
