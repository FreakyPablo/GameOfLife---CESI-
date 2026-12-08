#include "AffichageConsole.hpp"

#include <filesystem>
#include <iostream>

AffichageConsole::AffichageConsole(const std::string& dossierSortie) : dossierSortie(dossierSortie) {
}

void AffichageConsole::executer(Jeu& jeu) {
    std::filesystem::create_directories(dossierSortie);
    ecriture.ecrire(jeu.getGrille(), dossierSortie + "/iteration_0.txt");
    afficherIteration(jeu);
    while (!jeu.estTermine()) {
        jeu.iterer();
        ecriture.ecrire(jeu.getGrille(), dossierSortie + "/iteration_" + std::to_string(jeu.getIteration()) + ".txt");
        afficherIteration(jeu);
    }
    std::cout << "Simulation terminee apres " << jeu.getIteration() << " iterations. Resultats dans " << dossierSortie
              << std::endl;
}

void AffichageConsole::afficherIteration(const Jeu& jeu) const {
    std::cout << "Iteration " << jeu.getIteration() << " : " << jeu.getGrille().compterVivantes() << " cellules vivantes"
              << std::endl;
}
