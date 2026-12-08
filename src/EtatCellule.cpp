#include "EtatCellule.hpp"

// Destructeur défini ici : la table virtuelle de la classe est générée dans ce fichier.
EtatCellule::~EtatCellule() = default;

// Comportement par défaut : un état peut évoluer. Seuls les obstacles le redéfinissent.
bool EtatCellule::estModifiable() const {
    return true;
}
