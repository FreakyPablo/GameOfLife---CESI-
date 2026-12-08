#ifndef ETAT_VIVANT_HPP
#define ETAT_VIVANT_HPP

#include "EtatCellule.hpp"

// État « cellule vivante ».
// Il n'en existe qu'un seul objet (Singleton), partagé par toutes les cellules (Poids-mouche).
class EtatVivant : public EtatCellule {
public:
    // Renvoie l'unique objet EtatVivant.
    static const EtatVivant& instance();
    bool estVivante() const override;
    int getCode() const override;

private:
    // Constructeur privé : personne ne peut créer un autre objet EtatVivant.
    EtatVivant() = default;
};

#endif
