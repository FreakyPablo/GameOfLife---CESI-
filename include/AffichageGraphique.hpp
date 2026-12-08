#ifndef AFFICHAGE_GRAPHIQUE_HPP
#define AFFICHAGE_GRAPHIQUE_HPP

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

#include "Affichage.hpp"
#include "BibliothequeMotifs.hpp"
#include "EcritureFichier.hpp"

class AffichageGraphique : public Affichage {
public:
    AffichageGraphique(int tailleCellule, int delaiMs);
    void executer(Jeu& jeu) override;

private:
    void gererEvenements(Jeu& jeu);
    void gererClavier(sf::Keyboard::Key touche, Jeu& jeu);
    void gererSouris(Jeu& jeu);
    void dessinerGrille(const Grille& grille);
    void dessinerInfos(const Jeu& jeu);

    sf::RenderWindow fenetre;
    int tailleCellule;
    int delaiMs;
    bool enPause;
    bool torique;
    int indexMotif;
    BibliothequeMotifs motifs;
    EcritureFichier ecriture;
    std::vector<std::string> notationsRegles;
    int indexRegle;
};

#endif
