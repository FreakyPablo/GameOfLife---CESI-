#ifndef MOTIF_HPP
#define MOTIF_HPP

#include <string>
#include <vector>

#include "Grille.hpp"

// Motif pré-programmé (bonus) : un nom et une forme de cases vivantes (planeur, bloc...).
class Motif {
public:
    Motif(const std::string& nom, const std::vector<std::vector<bool>>& forme);
    std::string getNom() const;
    // Pose le motif avec son coin en haut à gauche en (ligne, colonne).
    void placer(Grille& grille, int ligne, int colonne) const;
    // Renvoie une copie tournée de 90° (pas encore reliée à une touche).
    Motif pivoter() const;

private:
    std::string nom;
    std::vector<std::vector<bool>> forme;
};

#endif
