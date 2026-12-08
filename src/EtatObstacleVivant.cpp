#include "EtatObstacleVivant.hpp"

const EtatObstacleVivant& EtatObstacleVivant::instance() {
    static const EtatObstacleVivant etatUnique;
    return etatUnique;
}

bool EtatObstacleVivant::estVivante() const {
    return true;
}

bool EtatObstacleVivant::estModifiable() const {
    return false;
}

int EtatObstacleVivant::getCode() const {
    return 2;
}
