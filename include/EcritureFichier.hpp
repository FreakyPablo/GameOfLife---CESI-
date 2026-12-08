#ifndef ECRITURE_FICHIER_HPP
#define ECRITURE_FICHIER_HPP

#include <string>

#include "Grille.hpp"

class EcritureFichier {
public:
    void ecrire(const Grille& grille, const std::string& chemin) const;
};

#endif
