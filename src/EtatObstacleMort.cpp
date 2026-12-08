#include "EtatObstacleMort.hpp"

// L'objet est créé au premier appel, puis c'est toujours le même qui est renvoyé (Singleton de Meyers).
const EtatObstacleMort& EtatObstacleMort::instance() {
    // Variable static locale : construite une seule fois, détruite à la fin du programme.
    static const EtatObstacleMort etatUnique;
    return etatUnique;
}

// Un obstacle mort ne compte pas comme vivant.
bool EtatObstacleMort::estVivante() const {
    return false;
}

// Un obstacle n'évolue jamais : la règle ne lui est pas appliquée.
bool EtatObstacleMort::estModifiable() const {
    return false;
}

// Code 3 dans les fichiers de grille.
int EtatObstacleMort::getCode() const {
    return 3;
}
