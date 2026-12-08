#ifndef MOTIF_HPP
#define MOTIF_HPP

#include <string>
#include <vector>

#include "Grille.hpp"

class Motif {
public:
    Motif(const std::string& nom, const std::vector<std::vector<bool>>& forme);
    std::string getNom() const;
    void placer(Grille& grille, int ligne, int colonne) const;
    Motif pivoter() const;

private:
    std::string nom;
    std::vector<std::vector<bool>> forme;
};

#endif
