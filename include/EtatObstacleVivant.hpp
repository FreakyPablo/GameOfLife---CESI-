#ifndef ETAT_OBSTACLE_VIVANT_HPP
#define ETAT_OBSTACLE_VIVANT_HPP

#include "EtatCellule.hpp"

// État « obstacle vivant » : compte comme vivant, mais ne change jamais.
// Il n'en existe qu'un seul objet (Singleton), partagé par toutes les cellules (Poids-mouche).
class EtatObstacleVivant : public EtatCellule {
public:
    // Renvoie l'unique objet EtatObstacleVivant.
    static const EtatObstacleVivant& instance();
    bool estVivante() const override;
    bool estModifiable() const override;
    int getCode() const override;

private:
    // Constructeur privé : personne ne peut créer un autre objet EtatObstacleVivant.
    EtatObstacleVivant() = default;
};

#endif
