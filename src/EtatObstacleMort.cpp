#include "EtatObstacleMort.hpp"

const EtatObstacleMort& EtatObstacleMort::instance() {
    static const EtatObstacleMort etatUnique;
    return etatUnique;
}

bool EtatObstacleMort::estVivante() const {
    return false;
}

bool EtatObstacleMort::estModifiable() const {
    return false;
}

int EtatObstacleMort::getCode() const {
    return 3;
}
