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

// Affiche les différentes façons de lancer le programme.
void afficherAide() {
    std::cout << "Utilisation :" << std::endl;
    std::cout << "  ./jeu --tests" << std::endl;
    std::cout << "  ./jeu <fichier> --console <nombre_iterations> [--torique]" << std::endl;
    std::cout << "  ./jeu <fichier> --graphique [--torique]" << std::endl;
}

// Point d'entrée : lit les options, crée les objets et lance le mode choisi.
// C'est le seul endroit qui connaît les classes concrètes (injection de dépendances).
int main(int argc, char* argv[]) {
    // On saute argv[0], qui est le nom du programme.
    std::vector<std::string> arguments(argv + 1, argv + argc);
    if (arguments.empty()) {
        afficherAide();
        return 1;
    }
    // Mode tests : lance les tests unitaires, renvoie 0 si tout réussit.
    if (arguments[0] == "--tests") {
        TestsUnitaires tests;
        return tests.lancerTous() ? 0 : 1;
    }

    std::string chemin = arguments[0];
    bool modeConsole = false;
    bool torique = false;
    // Valeur par défaut, remplacée par le nombre donné après --console.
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
        // Lève une ErreurFichier si le fichier est absent ou mal formé.
        Grille grille = lecture.lire(chemin);
        if (torique) {
            grille.setVoisinage(std::make_shared<VoisinageTorique>());
        }
        // La règle de Conway est créée ici et confiée au jeu.
        Jeu jeu(grille, std::make_unique<RegleConway>(), iterationMax);

        // Pointeur vers l'interface : console ou graphique, choisi ci-dessous.
        std::unique_ptr<Affichage> affichage;
        if (modeConsole) {
            std::string dossierSortie = std::filesystem::path(chemin).stem().string() + "_out";
            affichage = std::make_unique<AffichageConsole>(dossierSortie);
        } else {
            // Taille d'une case : environ 800 pixels pour la plus grande dimension, au moins 4 pixels.
            int tailleCellule = std::max(4, 800 / std::max(grille.getLignes(), grille.getColonnes()));
            affichage = std::make_unique<AffichageGraphique>(tailleCellule, 500);
        }
        // Appel polymorphe : lance le mode choisi.
        affichage->executer(jeu);
    // Erreur de fichier : message, puis code de retour 1.
    } catch (const ErreurFichier& erreur) {
        std::cerr << "Erreur : " << erreur.what() << std::endl;
        return 1;
    // Autre erreur (par exemple --console abc) : message, aide, puis code de retour 1.
    } catch (const std::exception& erreur) {
        std::cerr << "Erreur : " << erreur.what() << std::endl;
        afficherAide();
        return 1;
    }
    return 0;
}
