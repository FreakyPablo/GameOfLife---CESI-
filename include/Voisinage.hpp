#ifndef VOISINAGE_HPP
#define VOISINAGE_HPP

#include <string>
#include <utility>
#include <vector>

// Classe abstraite qui décide quelles cases sont voisines d'une case donnée (patron Strategy).
// La grille ne sait pas si elle est bornée ou torique : elle demande à son voisinage.
class Voisinage {
public:
    virtual ~Voisinage();
    // Renvoie les positions (ligne, colonne) des voisines. Reçoit les dimensions, pas la grille,
    // pour ne pas dépendre de la classe Grille.
    virtual std::vector<std::pair<int, int>> voisins(int ligne, int colonne, int lignes, int colonnes) const = 0;
    // "borne" ou "torique" : utilisé par l'interface graphique et par Motif.
    virtual std::string getNom() const = 0;
};

#endif
