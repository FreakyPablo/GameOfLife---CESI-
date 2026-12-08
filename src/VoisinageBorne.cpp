#include "VoisinageBorne.hpp"

// Parcourt les 8 cases autour (décalages de -1 à +1) et garde celles qui sont dans la grille.
std::vector<std::pair<int, int>> VoisinageBorne::voisins(int ligne, int colonne, int lignes, int colonnes) const {
    std::vector<std::pair<int, int>> positions;
    for (int decalageLigne = -1; decalageLigne <= 1; decalageLigne++) {
        for (int decalageColonne = -1; decalageColonne <= 1; decalageColonne++) {
            // Le décalage (0, 0) est la cellule elle-même : on la saute.
            if (decalageLigne == 0 && decalageColonne == 0) {
                continue;
            }
            int ligneVoisine = ligne + decalageLigne;
            int colonneVoisine = colonne + decalageColonne;
            // Une case de bord a moins de 8 voisines : 3 dans un coin, 5 sur un bord.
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
