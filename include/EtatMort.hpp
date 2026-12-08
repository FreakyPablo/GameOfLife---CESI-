#ifndef ETAT_MORT_HPP
#define ETAT_MORT_HPP

#include "EtatCellule.hpp"

// État « cellule morte ».
// Il n'en existe qu'un seul objet (Singleton), partagé par toutes les cellules (Poids-mouche).
class EtatMort : public EtatCellule {
public:
    // Renvoie l'unique objet EtatMort.
    static const EtatMort& instance();
    bool estVivante() const override;
    int getCode() const override;

private:
    // Constructeur privé : personne ne peut créer un autre objet EtatMort.
    EtatMort() = default;
};

#endif
