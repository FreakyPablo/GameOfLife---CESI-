#include "VoisinageTorique.hpp"

std::vector<std::pair<int, int>> VoisinageTorique::voisins(int ligne, int colonne, int lignes, int colonnes) const {
    std::vector<std::pair<int, int>> positions;
    for (int decalageLigne = -1; decalageLigne <= 1; decalageLigne++) {
        for (int decalageColonne = -1; decalageColonne <= 1; decalageColonne++) {
            if (decalageLigne == 0 && decalageColonne == 0) {
                continue;
            }
            int ligneVoisine = (ligne + decalageLigne) % lignes;
            int colonneVoisine = (colonne + decalageColonne) % colonnes;
            positions.push_back({ligneVoisine, colonneVoisine});
        }
    }
    return positions;
}

std::string VoisinageTorique::getNom() const {
    return "torique";
}
