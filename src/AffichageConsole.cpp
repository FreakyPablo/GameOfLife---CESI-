#include "AffichageConsole.hpp"

#include <filesystem>
#include <iostream>

AffichageConsole::AffichageConsole(const std::string& dossierSortie) : dossierSortie(dossierSortie) {
}

// Crée le dossier, écrit l'état initial, puis itère jusqu'à la fin de la simulation.
void AffichageConsole::executer(Jeu& jeu) {
    // Ne fait rien si le dossier existe déjà.
    std::filesystem::create_directories(dossierSortie);
    ecriture.ecrire(jeu.getGrille(), dossierSortie + "/iteration_0.txt");
    afficherIteration(jeu);
    // Une itération, puis un fichier iteration_k.txt.
    while (!jeu.estTermine()) {
        jeu.iterer();
        ecriture.ecrire(jeu.getGrille(), dossierSortie + "/iteration_" + std::to_string(jeu.getIteration()) + ".txt");
        afficherIteration(jeu);
    }
    std::cout << "Simulation terminee apres " << jeu.getIteration() << " iterations. Resultats dans " << dossierSortie
              << std::endl;
}

// Affiche le numéro de l'itération et le nombre de cellules vivantes.
void AffichageConsole::afficherIteration(const Jeu& jeu) const {
    std::cout << "Iteration " << jeu.getIteration() << " : " << jeu.getGrille().compterVivantes() << " cellules vivantes"
              << std::endl;
}
