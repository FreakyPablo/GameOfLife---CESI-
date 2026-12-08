#include "EtatObstacleVivant.hpp"

// L'objet est créé au premier appel, puis c'est toujours le même qui est renvoyé (Singleton de Meyers).
const EtatObstacleVivant& EtatObstacleVivant::instance() {
    // Variable static locale : construite une seule fois, détruite à la fin du programme.
    static const EtatObstacleVivant etatUnique;
    return etatUnique;
}

// Un obstacle vivant compte comme une voisine vivante.
bool EtatObstacleVivant::estVivante() const {
    return true;
}

// Un obstacle n'évolue jamais : la règle ne lui est pas appliquée.
bool EtatObstacleVivant::estModifiable() const {
    return false;
}

// Code 2 dans les fichiers de grille.
int EtatObstacleVivant::getCode() const {
    return 2;
}
