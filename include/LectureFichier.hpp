#ifndef LECTURE_FICHIER_HPP
#define LECTURE_FICHIER_HPP

#include <string>

#include "EtatCellule.hpp"
#include "Grille.hpp"

// Lit un fichier de grille et construit l'objet Grille correspondant.
class LectureFichier {
public:
    Grille lire(const std::string& chemin) const;

private:
    // Convertit un code du fichier (0 à 3) en état partagé.
    const EtatCellule& creerEtat(int code) const;
};

#endif
