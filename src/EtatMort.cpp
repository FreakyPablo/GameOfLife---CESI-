#include "EtatMort.hpp"

const EtatMort& EtatMort::instance() {
    static const EtatMort etatUnique;
    return etatUnique;
}

bool EtatMort::estVivante() const {
    return false;
}

int EtatMort::getCode() const {
    return 0;
}
