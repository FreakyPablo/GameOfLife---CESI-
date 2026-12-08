#include "AffichageConsole.hpp"
#include "AffichageGraphique.hpp"
#include "ErreurFichier.hpp"
#include "Jeu.hpp"
#include "LectureFichier.hpp"
#include "RegleConway.hpp"
#include "TestsUnitaires.hpp"
#include "VoisinageTorique.hpp"

#include <algorithm>
#include <filesystem>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

void afficherAide() {
    std::cout << "Utilisation :" << std::endl;
    std::cout << "  ./jeu --tests" << std::endl;
    std::cout << "  ./jeu <fichier> --console <nombre_iterations> [--torique]" << std::endl;
    std::cout << "  ./jeu <fichier> --graphique [--torique]" << std::endl;
}

int main(int argc, char* argv[]) {
    std::vector<std::string> arguments(argv + 1, argv + argc);
    if (arguments.empty()) {
        afficherAide();
        return 1;
    }
    if (arguments[0] == "--tests") {
        TestsUnitaires tests;
        return tests.lancerTous() ? 0 : 1;
    }

    std::string chemin = arguments[0];
    bool modeConsole = false;
    bool torique = false;
    int iterationMax = 1000000;
    try {
        for (std::size_t i = 1; i < arguments.size(); i++) {
            if (arguments[i] == "--console" && i + 1 < arguments.size()) {
                modeConsole = true;
                iterationMax = std::stoi(arguments[i + 1]);
                i++;
            } else if (arguments[i] == "--graphique") {
                modeConsole = false;
            } else if (arguments[i] == "--torique") {
                torique = true;
            } else {
                afficherAide();
                return 1;
            }
        }

        LectureFichier lecture;
        Grille grille = lecture.lire(chemin);
        if (torique) {
            grille.setVoisinage(std::make_shared<VoisinageTorique>());
        }
        Jeu jeu(grille, std::make_unique<RegleConway>(), iterationMax);

        std::unique_ptr<Affichage> affichage;
        if (modeConsole) {
            std::string dossierSortie = std::filesystem::path(chemin).stem().string() + "_out";
            affichage = std::make_unique<AffichageConsole>(dossierSortie);
        } else {
            int tailleCellule = std::max(4, 800 / std::max(grille.getLignes(), grille.getColonnes()));
            affichage = std::make_unique<AffichageGraphique>(tailleCellule, 500);
        }
        affichage->executer(jeu);
    } catch (const ErreurFichier& erreur) {
        std::cerr << "Erreur : " << erreur.what() << std::endl;
        return 1;
    } catch (const std::exception& erreur) {
        std::cerr << "Erreur : " << erreur.what() << std::endl;
        afficherAide();
        return 1;
    }
    return 0;
}
