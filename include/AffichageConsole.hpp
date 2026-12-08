#ifndef AFFICHAGE_CONSOLE_HPP
#define AFFICHAGE_CONSOLE_HPP

#include <string>

#include "Affichage.hpp"
#include "EcritureFichier.hpp"

class AffichageConsole : public Affichage {
public:
    explicit AffichageConsole(const std::string& dossierSortie);
    void executer(Jeu& jeu) override;

private:
    void afficherIteration(const Jeu& jeu) const;

    EcritureFichier ecriture;
    std::string dossierSortie;
};

#endif
