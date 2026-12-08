#include "Motif.hpp"
#include "EtatVivant.hpp"

Motif::Motif(const std::string& nom, const std::vector<std::vector<bool>>& forme) : nom(nom), forme(forme) {
}

std::string Motif::getNom() const {
    return nom;
}

void Motif::placer(Grille& grille, int ligne, int colonne) const {
    bool torique = grille.getVoisinage().getNom() == "torique";
    for (std::size_t i = 0; i < forme.size(); i++) {
        for (std::size_t j = 0; j < forme[i].size(); j++) {
            if (!forme[i][j]) {
                continue;
            }
            int ligneCible = ligne + static_cast<int>(i);
            int colonneCible = colonne + static_cast<int>(j);
            if (torique) {
                ligneCible = ligneCible % grille.getLignes();
                colonneCible = colonneCible % grille.getColonnes();
            }
            if (ligneCible < grille.getLignes() && colonneCible < grille.getColonnes()) {
                grille.getCellule(ligneCible, colonneCible).setEtat(EtatVivant::instance());
            }
        }
    }
}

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
