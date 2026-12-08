#ifndef VOISINAGE_HPP
#define VOISINAGE_HPP

#include <string>
#include <utility>
#include <vector>

class Voisinage {
public:
    virtual ~Voisinage();
    virtual std::vector<std::pair<int, int>> voisins(int ligne, int colonne, int lignes, int colonnes) const = 0;
    virtual std::string getNom() const = 0;
};

#endif
