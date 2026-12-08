#ifndef LECTURE_FICHIER_HPP
#define LECTURE_FICHIER_HPP

#include <string>

#include "EtatCellule.hpp"
#include "Grille.hpp"

class LectureFichier {
public:
    Grille lire(const std::string& chemin) const;

private:
    const EtatCellule& creerEtat(int code) const;
};

#endif
