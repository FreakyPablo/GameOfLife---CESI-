#ifndef AFFICHAGE_HPP
#define AFFICHAGE_HPP

#include "Jeu.hpp"

// Interface d'un mode d'exécution : « prends ce jeu et fais-le tourner ».
class Affichage {
public:
    virtual ~Affichage();
    // Implémentée par AffichageConsole et AffichageGraphique.
    virtual void executer(Jeu& jeu) = 0;
};

#endif
