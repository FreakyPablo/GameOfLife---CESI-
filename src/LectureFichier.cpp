#include "LectureFichier.hpp"
#include "ErreurFichier.hpp"
#include "EtatMort.hpp"
#include "EtatObstacleMort.hpp"
#include "EtatObstacleVivant.hpp"
#include "EtatVivant.hpp"

#include <fstream>

Grille LectureFichier::lire(const std::string& chemin) const {
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw ErreurFichier("Impossible d'ouvrir le fichier : " + chemin);
    }
    int lignes = 0;
    int colonnes = 0;
    if (!(fichier >> lignes >> colonnes) || lignes <= 0 || colonnes <= 0) {
        throw ErreurFichier("Dimensions invalides dans le fichier : " + chemin);
    }
    Grille grille(lignes, colonnes);
    for (int ligne = 0; ligne < lignes; ligne++) {
        for (int colonne = 0; colonne < colonnes; colonne++) {
            int code = 0;
            if (!(fichier >> code)) {
                throw ErreurFichier("Valeur manquante ligne " + std::to_string(ligne + 1) + " colonne " +
                                    std::to_string(colonne + 1));
            }
            grille.getCellule(ligne, colonne).setEtat(creerEtat(code));
        }
    }
    return grille;
}

const EtatCellule& LectureFichier::creerEtat(int code) const {
    if (code == 1) {
        return EtatVivant::instance();
    }
    if (code == 2) {
        return EtatObstacleVivant::instance();
    }
    if (code == 3) {
        return EtatObstacleMort::instance();
    }
    return EtatMort::instance();
}
