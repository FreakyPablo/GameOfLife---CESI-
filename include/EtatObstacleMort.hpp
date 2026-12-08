#ifndef ETAT_OBSTACLE_MORT_HPP
#define ETAT_OBSTACLE_MORT_HPP

#include "EtatCellule.hpp"

class EtatObstacleMort : public EtatCellule {
public:
    static const EtatObstacleMort& instance();
    bool estVivante() const override;
    bool estModifiable() const override;
    int getCode() const override;

private:
    EtatObstacleMort() = default;
};

#endif
