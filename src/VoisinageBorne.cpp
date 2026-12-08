#include "VoisinageBorne.hpp"

std::vector<std::pair<int, int>> VoisinageBorne::voisins(int ligne, int colonne, int lignes, int colonnes) const {
    std::vector<std::pair<int, int>> positions;
    for (int decalageLigne = -1; decalageLigne <= 1; decalageLigne++) {
        for (int decalageColonne = -1; decalageColonne <= 1; decalageColonne++) {
            if (decalageLigne == 0 && decalageColonne == 0) {
                continue;
            }
            int ligneVoisine = ligne + decalageLigne;
            int colonneVoisine = colonne + decalageColonne;
            if (ligneVoisine >= 0 && ligneVoisine < lignes && colonneVoisine >= 0 && colonneVoisine < colonnes) {
                positions.push_back({ligneVoisine, colonneVoisine});
            }
        }
    }
    return positions;
}

std::string VoisinageBorne::getNom() const {
    return "borne";
}
