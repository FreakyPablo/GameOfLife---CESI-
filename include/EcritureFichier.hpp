#ifndef ECRITURE_FICHIER_HPP
#define ECRITURE_FICHIER_HPP

#include <string>

#include "Grille.hpp"

// Écrit une grille dans un fichier, au même format que l'entrée (le fichier peut donc être relu).
class EcritureFichier {
public:
    void ecrire(const Grille& grille, const std::string& chemin) const;
};

#endif
