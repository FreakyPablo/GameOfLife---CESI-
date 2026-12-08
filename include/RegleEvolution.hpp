#ifndef REGLE_EVOLUTION_HPP
#define REGLE_EVOLUTION_HPP

#include <string>

#include "EtatCellule.hpp"

// Classe abstraite d'une règle d'évolution (patron Strategy) : changer de règle revient à
// donner un autre objet au jeu, sans modifier le reste du code.
class RegleEvolution {
public:
    virtual ~RegleEvolution();
    // À partir de l'état actuel et du nombre de voisines vivantes, renvoie le nouvel état (un état partagé).
    virtual const EtatCellule& calculerEtat(const EtatCellule& etatActuel, int nbVoisines) const = 0;
    // Nom de la règle, par exemple "B3/S23".
    virtual std::string getNom() const = 0;
};

#endif
