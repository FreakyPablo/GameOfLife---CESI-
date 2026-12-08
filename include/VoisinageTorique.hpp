#ifndef VOISINAGE_TORIQUE_HPP
#define VOISINAGE_TORIQUE_HPP

#include "Voisinage.hpp"

// Grille torique (bonus) : les bords opposés se touchent, chaque case a toujours 8 voisines.
class VoisinageTorique : public Voisinage {
public:
    std::vector<std::pair<int, int>> voisins(int ligne, int colonne, int lignes, int colonnes) const override;
    std::string getNom() const override;
};

#endif
