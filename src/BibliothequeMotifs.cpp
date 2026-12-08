#include "BibliothequeMotifs.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>

void BibliothequeMotifs::chargerDossier(const std::string& chemin) {
    if (!std::filesystem::is_directory(chemin)) {
        return;
    }
    std::vector<std::filesystem::path> fichiers;
    for (const std::filesystem::directory_entry& entree : std::filesystem::directory_iterator(chemin)) {
        if (entree.path().extension() == ".txt") {
            fichiers.push_back(entree.path());
        }
    }
    std::sort(fichiers.begin(), fichiers.end());
    for (const std::filesystem::path& cheminFichier : fichiers) {
        std::ifstream fichier(cheminFichier);
        int lignes = 0;
        int colonnes = 0;
        fichier >> lignes >> colonnes;
        std::vector<std::vector<bool>> forme(lignes, std::vector<bool>(colonnes, false));
        for (int ligne = 0; ligne < lignes; ligne++) {
            for (int colonne = 0; colonne < colonnes; colonne++) {
                int valeur = 0;
                fichier >> valeur;
                forme[ligne][colonne] = valeur == 1;
            }
        }
        ajouter(Motif(cheminFichier.stem().string(), forme));
    }
}

void BibliothequeMotifs::ajouter(const Motif& motif) {
    motifs.push_back(motif);
}

const Motif& BibliothequeMotifs::getMotif(int index) const {
    return motifs.at(index);
}

int BibliothequeMotifs::taille() const {
    return static_cast<int>(motifs.size());
}
