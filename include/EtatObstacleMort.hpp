#ifndef ETAT_OBSTACLE_MORT_HPP
#define ETAT_OBSTACLE_MORT_HPP

#include "EtatCellule.hpp"

// État « obstacle mort » : compte comme mort, et ne change jamais.
// Il n'en existe qu'un seul objet (Singleton), partagé par toutes les cellules (Poids-mouche).
class EtatObstacleMort : public EtatCellule {
public:
    // Renvoie l'unique objet EtatObstacleMort.
    static const EtatObstacleMort& instance();
    bool estVivante() const override;
    bool estModifiable() const override;
    int getCode() const override;

private:
    // Constructeur privé : personne ne peut créer un autre objet EtatObstacleMort.
    EtatObstacleMort() = default;
};

#endif
