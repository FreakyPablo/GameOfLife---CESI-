#ifndef AFFICHAGE_HPP
#define AFFICHAGE_HPP

#include "Jeu.hpp"

class Affichage {
public:
    virtual ~Affichage();
    virtual void executer(Jeu& jeu) = 0;
};

#endif
