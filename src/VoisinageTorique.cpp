#include "VoisinageTorique.hpp"

// Même parcours que VoisinageBorne, mais les positions qui sortent de la grille
// sont repliées de l'autre côté.
std::vector<std::pair<int, int>> VoisinageTorique::voisins(int ligne, int colonne, int lignes, int colonnes) const {
    std::vector<std::pair<int, int>> positions;
    for (int decalageLigne = -1; decalageLigne <= 1; decalageLigne++) {
        for (int decalageColonne = -1; decalageColonne <= 1; decalageColonne++) {
            // On saute la cellule elle-même.
            if (decalageLigne == 0 && decalageColonne == 0) {
                continue;
            }
            // Repli avec le modulo. Attention : en C++, -1 % 10 vaut -1 et non 9.
            int ligneVoisine = (ligne + decalageLigne) % lignes;
            int colonneVoisine = (colonne + decalageColonne) % colonnes;
            if (ligneVoisine < 0) {
                ligneVoisine = lignes - 1;
            }
            positions.push_back({ligneVoisine, colonneVoisine});
        }
    }
    return positions;
}

std::string VoisinageTorique::getNom() const {
    return "torique";
}
