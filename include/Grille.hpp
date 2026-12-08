#ifndef GRILLE_HPP
#define GRILLE_HPP

#include <memory>
#include <vector>

#include "Cellule.hpp"
#include "Voisinage.hpp"

// Grille rectangulaire de cellules. Elle sait compter les voisines vivantes d'une case,
// et elle délègue le choix des voisines à un objet Voisinage (borné ou torique).
class Grille {
public:
    Grille(int lignes, int colonnes);
    int getLignes() const;
    int getColonnes() const;
    // Accès en lecture (grille constante) ; la version suivante permet de modifier la cellule.
    const Cellule& getCellule(int ligne, int colonne) const;
    Cellule& getCellule(int ligne, int colonne);
    int compterVoisinesVivantes(int ligne, int colonne) const;
    void setVoisinage(std::shared_ptr<Voisinage> nouveauVoisinage);
    const Voisinage& getVoisinage() const;
    int compterVivantes() const;
    // Deux grilles sont égales si elles ont la même taille et les mêmes états, case par case.
    bool operator==(const Grille& autre) const;

private:
    int lignes;
    int colonnes;
    // Toutes les cellules dans un seul tableau, rangées ligne par ligne.
    std::vector<Cellule> cellules;
    // Partagé entre les deux grilles du jeu, d'où le shared_ptr.
    std::shared_ptr<Voisinage> voisinage;
};

#endif
