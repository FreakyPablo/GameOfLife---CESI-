#ifndef ETAT_VIVANT_HPP
#define ETAT_VIVANT_HPP

#include "EtatCellule.hpp"

class EtatVivant : public EtatCellule {
public:
    static const EtatVivant& instance();
    bool estVivante() const override;
    int getCode() const override;

private:
    EtatVivant() = default;
};

#endif
