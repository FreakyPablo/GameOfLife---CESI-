#ifndef REGLE_BS_HPP
#define REGLE_BS_HPP

#include <set>
#include <string>

#include "RegleEvolution.hpp"

class RegleBS : public RegleEvolution {
public:
    explicit RegleBS(const std::string& notation);
    const EtatCellule& calculerEtat(const EtatCellule& etatActuel, int nbVoisines) const override;
    std::string getNom() const override;

private:
    std::set<int> naissance;
    std::set<int> survie;
    std::string nom;
};

#endif
