#ifndef REGLE_BS_HPP
#define REGLE_BS_HPP

#include <set>
#include <string>

#include "RegleEvolution.hpp"

// Règle paramétrable par sa notation, par exemple "B36/S23" (HighLife). Utilisée par la touche R.
class RegleBS : public RegleEvolution {
public:
    explicit RegleBS(const std::string& notation);
    const EtatCellule& calculerEtat(const EtatCellule& etatActuel, int nbVoisines) const override;
    std::string getNom() const override;

private:
    // Nombres de voisines qui font naître une cellule morte.
    std::set<int> naissance;
    // Nombres de voisines qui maintiennent une cellule vivante.
    std::set<int> survie;
    std::string nom;
};

#endif
