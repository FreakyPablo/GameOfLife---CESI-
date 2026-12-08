#ifndef ETAT_MORT_HPP
#define ETAT_MORT_HPP

#include "EtatCellule.hpp"

class EtatMort : public EtatCellule {
public:
    static const EtatMort& instance();
    bool estVivante() const override;
    int getCode() const override;

private:
    EtatMort() = default;
};

#endif
