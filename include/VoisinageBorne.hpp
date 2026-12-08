#ifndef VOISINAGE_BORNE_HPP
#define VOISINAGE_BORNE_HPP

#include "Voisinage.hpp"

class VoisinageBorne : public Voisinage {
public:
    std::vector<std::pair<int, int>> voisins(int ligne, int colonne, int lignes, int colonnes) const override;
    std::string getNom() const override;
};

#endif
