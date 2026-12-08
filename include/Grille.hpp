#ifndef GRILLE_HPP
#define GRILLE_HPP

#include <memory>
#include <vector>

#include "Cellule.hpp"
#include "Voisinage.hpp"

class Grille {
public:
    Grille(int lignes, int colonnes);
    int getLignes() const;
    int getColonnes() const;
    const Cellule& getCellule(int ligne, int colonne) const;
    Cellule& getCellule(int ligne, int colonne);
    int compterVoisinesVivantes(int ligne, int colonne) const;
    void setVoisinage(std::shared_ptr<Voisinage> nouveauVoisinage);
    const Voisinage& getVoisinage() const;
    int compterVivantes() const;
    bool operator==(const Grille& autre) const;

private:
    int lignes;
    int colonnes;
    std::vector<Cellule> cellules;
    std::shared_ptr<Voisinage> voisinage;
};

#endif
