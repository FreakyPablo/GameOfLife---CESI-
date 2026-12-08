#include "EtatVivant.hpp"

const EtatVivant& EtatVivant::instance() {
    static const EtatVivant etatUnique;
    return etatUnique;
}

bool EtatVivant::estVivante() const {
    return true;
}

int EtatVivant::getCode() const {
    return 1;
}
