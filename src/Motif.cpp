#include "Motif.hpp"
#include "EtatVivant.hpp"

Motif::Motif(const std::string& nom, const std::vector<std::vector<bool>>& forme) : nom(nom), forme(forme) {
}

std::string Motif::getNom() const {
    return nom;
}

// Seules les cases vraies du motif sont posées : le reste de la grille ne change pas.
void Motif::placer(Grille& grille, int ligne, int colonne) const {
    // En mode torique, les cases qui dépassent réapparaissent de l'autre côté de la grille.
    bool torique = grille.getVoisinage().getNom() == "torique";
    for (std::size_t i = 0; i < forme.size(); i++) {
        for (std::size_t j = 0; j < forme[i].size(); j++) {
            if (!forme[i][j]) {
                continue;
            }
            int ligneCible = ligne + static_cast<int>(i);
            int colonneCible = colonne + static_cast<int>(j);
            if (torique) {
                ligneCible = (ligneCible % grille.getLignes() + grille.getLignes()) % grille.getLignes();
                colonneCible = (colonneCible % grille.getColonnes() + grille.getColonnes()) % grille.getColonnes();
            }
            // On ne pose que les cases qui tombent dans la grille.
            if (ligneCible >= 0 && ligneCible < grille.getLignes() && colonneCible >= 0 &&
                colonneCible < grille.getColonnes()) {
                grille.getCellule(ligneCible, colonneCible).setEtat(EtatVivant::instance());
            }
        }
    }
}

// Rotation d'un quart de tour dans le sens horaire : la case (i, j) va en (j, hauteur - 1 - i).
Motif Motif::pivoter() const {
    std::size_t hauteur = forme.size();
    std::size_t largeur = hauteur > 0 ? forme[0].size() : 0;
    std::vector<std::vector<bool>> nouvelleForme(largeur, std::vector<bool>(hauteur, false));
    for (std::size_t i = 0; i < hauteur; i++) {
        for (std::size_t j = 0; j < largeur; j++) {
            nouvelleForme[j][hauteur - 1 - i] = forme[i][j];
        }
    }
    return Motif(nom, nouvelleForme);
}
