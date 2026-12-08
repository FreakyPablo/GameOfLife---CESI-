#include "RegleConway.hpp"
#include "EtatMort.hpp"
#include "EtatVivant.hpp"

// Cellule vivante : elle survit avec 2 ou 3 voisines, sinon elle meurt (isolement ou surpopulation).
// Cellule morte : elle naît avec exactement 3 voisines.
const EtatCellule& RegleConway::calculerEtat(const EtatCellule& etatActuel, int nbVoisines) const {
    if (etatActuel.estVivante()) {
        if (nbVoisines == 2 || nbVoisines == 3) {
            return EtatVivant::instance();
        }
        return EtatMort::instance();
    }
    if (nbVoisines == 3) {
        return EtatVivant::instance();
    }
    return EtatMort::instance();
}

std::string RegleConway::getNom() const {
    return "B3/S23";
}
