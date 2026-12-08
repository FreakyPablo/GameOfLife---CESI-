#ifndef ETAT_OBSTACLE_VIVANT_HPP
#define ETAT_OBSTACLE_VIVANT_HPP

#include "EtatCellule.hpp"

class EtatObstacleVivant : public EtatCellule {
public:
    static const EtatObstacleVivant& instance();
    bool estVivante() const override;
    bool estModifiable() const override;
    int getCode() const override;

private:
    EtatObstacleVivant() = default;
};

#endif
