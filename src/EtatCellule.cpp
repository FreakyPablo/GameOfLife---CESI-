#include "EtatCellule.hpp"

EtatCellule::~EtatCellule() = default;

bool EtatCellule::estModifiable() const {
    return true;
}
