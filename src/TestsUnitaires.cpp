#include "TestsUnitaires.hpp"
#include "ErreurFichier.hpp"
#include "EtatMort.hpp"
#include "EtatObstacleMort.hpp"
#include "EtatObstacleVivant.hpp"
#include "EtatVivant.hpp"
#include "Jeu.hpp"
#include "LectureFichier.hpp"
#include "RegleConway.hpp"
#include "VoisinageTorique.hpp"

#include <exception>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <utility>

bool TestsUnitaires::verifier(const Grille& initiale, const Grille& attendue, int n,
                              std::unique_ptr<RegleEvolution> regle) const {
    Jeu jeu(initiale, std::move(regle), n);
    for (int i = 0; i < n; i++) {
        jeu.iterer();
    }
    return jeu.getGrille() == attendue;
}

bool TestsUnitaires::lancerTous() const {
    std::vector<std::pair<std::string, std::function<bool()>>> tests = {
        {"Bloc stable", [this] { return testBloc(); }},
        {"Clignotant", [this] { return testClignotant(); }},
        {"Planeur", [this] { return testPlaneur(); }},
        {"Bords toriques", [this] { return testBordsToriques(); }},
        {"Obstacles", [this] { return testObstacles(); }},
        {"Lecture invalide", [this] { return testLectureInvalide(); }},
    };
    int reussis = 0;
    for (const std::pair<std::string, std::function<bool()>>& test : tests) {
        try {
            if (test.second()) {
                std::cout << "[OK]    " << test.first << std::endl;
                reussis++;
            } else {
                std::cout << "[ECHEC] " << test.first << std::endl;
            }
        } catch (const std::exception& erreur) {
            std::cout << "[ECHEC] " << test.first << " : exception " << erreur.what() << std::endl;
        }
    }
    std::cout << reussis << " / " << tests.size() << " tests reussis" << std::endl;
    return reussis == static_cast<int>(tests.size());
}

Grille TestsUnitaires::creerGrille(const std::vector<std::string>& lignes) const {
    Grille grille(static_cast<int>(lignes.size()), static_cast<int>(lignes[0].size()));
    for (std::size_t ligne = 0; ligne < lignes.size(); ligne++) {
        for (std::size_t colonne = 0; colonne < lignes[ligne].size(); colonne++) {
            char symbole = lignes[ligne][colonne];
            Cellule& cellule = grille.getCellule(static_cast<int>(ligne), static_cast<int>(colonne));
            if (symbole == '#') {
                cellule.setEtat(EtatVivant::instance());
            } else if (symbole == 'O') {
                cellule.setEtat(EtatObstacleVivant::instance());
            } else if (symbole == 'X') {
                cellule.setEtat(EtatObstacleMort::instance());
            } else {
                cellule.setEtat(EtatMort::instance());
            }
        }
    }
    return grille;
}

bool TestsUnitaires::testBloc() const {
    Grille bloc = creerGrille({"....", ".##.", ".##.", "...."});
    return verifier(bloc, bloc, 5, std::make_unique<RegleConway>());
}

bool TestsUnitaires::testClignotant() const {
    Grille vertical = creerGrille({".....", "..#..", "..#..", "..#..", "....."});
    Grille horizontal = creerGrille({".....", ".....", ".###.", ".....", "....."});
    return verifier(vertical, horizontal, 1, std::make_unique<RegleConway>()) &&
           verifier(vertical, vertical, 2, std::make_unique<RegleConway>());
}

bool TestsUnitaires::testPlaneur() const {
    Grille depart = creerGrille({"..#...", "...#..", ".###..", "......", "......", "......"});
    Grille arrivee = creerGrille({"......", "...#..", "....#.", "..###.", "......", "......"});
    return verifier(depart, arrivee, 4, std::make_unique<RegleConway>());
}

bool TestsUnitaires::testBordsToriques() const {
    Grille depart = creerGrille({".....", ".....", "##..#", ".....", "....."});
    Grille arrivee = creerGrille({".....", "#....", "#....", "#....", "....."});
    depart.setVoisinage(std::make_shared<VoisinageTorique>());
    return verifier(depart, arrivee, 1, std::make_unique<RegleConway>());
}

bool TestsUnitaires::testObstacles() const {
    Grille depart = creerGrille({".....O", "......", "......", ".###..", "..X...", "......"});
    Grille arrivee = creerGrille({".....O", "......", "..#...", "..#...", "..X...", "......"});
    return verifier(depart, arrivee, 1, std::make_unique<RegleConway>());
}

bool TestsUnitaires::testLectureInvalide() const {
    LectureFichier lecture;
    std::string chemin = (std::filesystem::temp_directory_path() / "jeu_de_la_vie_test.txt").string();
    std::vector<std::string> contenus = {"2 2\n1 5\n0 1\n", "2 2\n1 0\n0\n", "0 3\n"};
    for (const std::string& contenu : contenus) {
        std::ofstream fichier(chemin);
        fichier << contenu;
        fichier.close();
        bool erreurLevee = false;
        try {
            lecture.lire(chemin);
        } catch (const ErreurFichier&) {
            erreurLevee = true;
        }
        std::filesystem::remove(chemin);
        if (!erreurLevee) {
            return false;
        }
    }
    bool fichierAbsentDetecte = false;
    try {
        lecture.lire("fichier_qui_n_existe_pas.txt");
    } catch (const ErreurFichier&) {
        fichierAbsentDetecte = true;
    }
    return fichierAbsentDetecte;
}
