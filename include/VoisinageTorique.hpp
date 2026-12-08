#ifndef VOISINAGE_TORIQUE_HPP
#define VOISINAGE_TORIQUE_HPP

#include "Voisinage.hpp"

class VoisinageTorique : public Voisinage {
public:
    std::vector<std::pair<int, int>> voisins(int ligne, int colonne, int lignes, int colonnes) const override;
    std::string getNom() const override;
};

#endif
