#include "EtatVivant.hpp"

// L'objet est créé au premier appel, puis c'est toujours le même qui est renvoyé (Singleton de Meyers).
const EtatVivant& EtatVivant::instance() {
    // Variable static locale : construite une seule fois, détruite à la fin du programme.
    static const EtatVivant etatUnique;
    return etatUnique;
}

// Une cellule vivante compte comme vivante.
bool EtatVivant::estVivante() const {
    return true;
}

// Code 1 dans les fichiers de grille.
int EtatVivant::getCode() const {
    return 1;
}
