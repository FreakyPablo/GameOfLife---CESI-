#ifndef AFFICHAGE_GRAPHIQUE_HPP
#define AFFICHAGE_GRAPHIQUE_HPP

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

#include "Affichage.hpp"
#include "BibliothequeMotifs.hpp"
#include "EcritureFichier.hpp"

// Mode graphique avec SFML. C'est la seule classe du projet qui utilise SFML.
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

    // La fenêtre SFML.
    sf::RenderWindow fenetre;
    int tailleCellule;
    // Temps minimum entre deux itérations, réglable avec les flèches.
    int delaiMs;
    bool enPause;
    bool torique;
    int indexMotif;
    BibliothequeMotifs motifs;
    EcritureFichier ecriture;
    // Règles proposées par la touche R.
    std::vector<std::string> notationsRegles;
    int indexRegle;
};

#endif
