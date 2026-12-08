#include "AffichageGraphique.hpp"
#include "EtatMort.hpp"
#include "EtatVivant.hpp"
#include "RegleBS.hpp"
#include "VoisinageBorne.hpp"
#include "VoisinageTorique.hpp"

#include <memory>

AffichageGraphique::AffichageGraphique(int tailleCellule, int delaiMs)
    : tailleCellule(tailleCellule),
      delaiMs(delaiMs),
      enPause(false),
      torique(false),
      indexMotif(0),
      notationsRegles({"B3/S23", "B36/S23", "B2/S", "B3678/S34678"}),
      indexRegle(0) {
    motifs.chargerDossier("motifs");
}

void AffichageGraphique::executer(Jeu& jeu) {
    const Grille& grille = jeu.getGrille();
    torique = grille.getVoisinage().getNom() == "torique";
    fenetre.create(sf::VideoMode(grille.getColonnes() * tailleCellule, grille.getLignes() * tailleCellule),
                   "Jeu de la vie");
    fenetre.setFramerateLimit(60);
    sf::Clock horloge;
    while (fenetre.isOpen()) {
        gererEvenements(jeu);
        if (!enPause && horloge.getElapsedTime().asMilliseconds() >= delaiMs) {
            jeu.iterer();
            horloge.restart();
            if (jeu.estTermine()) {
                enPause = true;
            }
        }
        dessinerGrille(jeu.getGrille());
        dessinerInfos(jeu);
    }
}

void AffichageGraphique::gererEvenements(Jeu& jeu) {
    sf::Event evenement;
    while (fenetre.pollEvent(evenement)) {
        if (evenement.type == sf::Event::Closed) {
            fenetre.close();
        } else if (evenement.type == sf::Event::KeyPressed) {
            gererClavier(evenement.key.code, jeu);
        }
    }
    if (fenetre.hasFocus() &&
        (sf::Mouse::isButtonPressed(sf::Mouse::Left) || sf::Mouse::isButtonPressed(sf::Mouse::Right))) {
        gererSouris(jeu);
    }
}

void AffichageGraphique::gererClavier(sf::Keyboard::Key touche, Jeu& jeu) {
    if (touche >= sf::Keyboard::Num1 && touche <= sf::Keyboard::Num9) {
        int index = touche - sf::Keyboard::Num1;
        if (index < motifs.taille()) {
            indexMotif = index;
            sf::Vector2i position = sf::Mouse::getPosition(fenetre);
            motifs.getMotif(indexMotif).placer(jeu.modifierGrille(), position.y / tailleCellule,
                                               position.x / tailleCellule);
        }
    } else if (touche == sf::Keyboard::R) {
        indexRegle = (indexRegle + 1) % static_cast<int>(notationsRegles.size());
        jeu.setRegle(std::make_unique<RegleBS>(notationsRegles[indexRegle]));
    } else if (touche == sf::Keyboard::T) {
        torique = !torique;
        if (torique) {
            jeu.modifierGrille().setVoisinage(std::make_shared<VoisinageTorique>());
        } else {
            jeu.modifierGrille().setVoisinage(std::make_shared<VoisinageBorne>());
        }
    } else if (touche == sf::Keyboard::Space) {
        enPause = !enPause;
    } else if (touche == sf::Keyboard::Add || touche == sf::Keyboard::Up) {
        delaiMs = delaiMs > 20 ? delaiMs - 20 : 0;
    } else if (touche == sf::Keyboard::Subtract || touche == sf::Keyboard::Down) {
        delaiMs = delaiMs + 20;
    } else if (touche == sf::Keyboard::S) {
        ecriture.ecrire(jeu.getGrille(), "sauvegarde.txt");
    }
}

void AffichageGraphique::gererSouris(Jeu& jeu) {
    sf::Vector2i position = sf::Mouse::getPosition(fenetre);
    int ligne = position.y / tailleCellule;
    int colonne = position.x / tailleCellule;
    const Grille& grille = jeu.getGrille();
    if (position.x < 0 || position.y < 0 || ligne >= grille.getLignes() || colonne >= grille.getColonnes()) {
        return;
    }
    if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
        jeu.modifierGrille().getCellule(ligne, colonne).setEtat(EtatVivant::instance());
    } else {
        jeu.modifierGrille().getCellule(ligne, colonne).setEtat(EtatMort::instance());
    }
}

void AffichageGraphique::dessinerGrille(const Grille& grille) {
    fenetre.clear(sf::Color(30, 30, 30));
    sf::RectangleShape carre(sf::Vector2f(tailleCellule - 1.0f, tailleCellule - 1.0f));
    for (int ligne = 0; ligne < grille.getLignes(); ligne++) {
        for (int colonne = 0; colonne < grille.getColonnes(); colonne++) {
            const Cellule& cellule = grille.getCellule(ligne, colonne);
            if (cellule.estVivante() && cellule.estModifiable()) {
                carre.setFillColor(sf::Color::White);
            } else if (cellule.estVivante()) {
                carre.setFillColor(sf::Color(230, 140, 40));
            } else if (!cellule.estModifiable()) {
                carre.setFillColor(sf::Color(120, 40, 40));
            } else {
                continue;
            }
            carre.setPosition(colonne * tailleCellule, ligne * tailleCellule);
            fenetre.draw(carre);
        }
    }
    fenetre.display();
}

void AffichageGraphique::dessinerInfos(const Jeu& jeu) {
    std::string titre = "Jeu de la vie | Iteration " + std::to_string(jeu.getIteration()) + " | Vivantes " +
                        std::to_string(jeu.getGrille().compterVivantes()) + " | Regle " + jeu.getRegle().getNom() +
                        " | " + std::to_string(delaiMs) + " ms" + (torique ? " | Torique" : "") +
                        (enPause ? " | Pause" : "");
    fenetre.setTitle(titre);
}
