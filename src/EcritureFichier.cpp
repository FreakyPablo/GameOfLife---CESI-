#include "EcritureFichier.hpp"
#include "ErreurFichier.hpp"

#include <fstream>

// Dimensions sur la première ligne, puis une ligne de codes par ligne de la grille.
void EcritureFichier::ecrire(const Grille& grille, const std::string& chemin) const {
    std::ofstream fichier(chemin);
    if (!fichier) {
        throw ErreurFichier("Impossible d'ecrire le fichier : " + chemin);
    }
    fichier << grille.getLignes() << " " << grille.getColonnes() << "\n";
    for (int ligne = 0; ligne < grille.getLignes(); ligne++) {
        for (int colonne = 0; colonne < grille.getColonnes(); colonne++) {
            if (colonne > 0) {
                fichier << " ";
            }
            fichier << grille.getCellule(ligne, colonne).getEtat().getCode();
        }
        fichier << "\n";
    }
}
