#include "EtatMort.hpp"

// L'objet est créé au premier appel, puis c'est toujours le même qui est renvoyé (Singleton de Meyers).
const EtatMort& EtatMort::instance() {
    // Variable static locale : construite une seule fois, détruite à la fin du programme.
    static const EtatMort etatUnique;
    return etatUnique;
}

// Une cellule morte ne compte pas comme vivante.
bool EtatMort::estVivante() const {
    return false;
}

// Code 0 dans les fichiers de grille.
int EtatMort::getCode() const {
    return 0;
}
