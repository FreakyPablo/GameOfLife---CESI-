#include "AffichageGraphique.hpp"
#include "EtatMort.hpp"
#include "EtatVivant.hpp"
#include "RegleBS.hpp"
#include "VoisinageBorne.hpp"
#include "VoisinageTorique.hpp"

#include <memory>

// Réglages de départ, puis chargement des motifs du dossier motifs/.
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

// Ouvre la fenêtre, puis tourne en boucle jusqu'à ce qu'elle soit fermée.
void AffichageGraphique::executer(Jeu& jeu) {
    const Grille& grille = jeu.getGrille();
    torique = grille.getVoisinage().getNom() == "torique";
    fenetre.create(sf::VideoMode(grille.getColonnes() * tailleCellule, grille.getLignes() * tailleCellule),
                   "Jeu de la vie");
    // Au plus 60 images par seconde.
    fenetre.setFramerateLimit(60);
    sf::Clock horloge;
    while (fenetre.isOpen()) {
        gererEvenements(jeu);
        // On n'itère que si la simulation n'est pas en pause et que le délai est écoulé.
        if (!enPause && horloge.getElapsedTime().asMilliseconds() >= delaiMs) {
            jeu.iterer();
            horloge.restart();
            // Simulation terminée : on met en pause au lieu de fermer la fenêtre.
            if (jeu.estTermine()) {
                enPause = true;
            }
        }
        dessinerGrille(jeu.getGrille());
        dessinerInfos(jeu);
    }
}

// Traite les événements en attente (fermeture, touches), puis l'état de la souris.
void AffichageGraphique::gererEvenements(Jeu& jeu) {
    sf::Event evenement;
    while (fenetre.pollEvent(evenement)) {
        if (evenement.type == sf::Event::Closed) {
            fenetre.close();
        } else if (evenement.type == sf::Event::KeyPressed) {
            gererClavier(evenement.key.code, jeu);
        }
    }
    // La souris est lue directement : maintenir le bouton permet de dessiner en glissant.
    if (fenetre.hasFocus() &&
        (sf::Mouse::isButtonPressed(sf::Mouse::Left) || sf::Mouse::isButtonPressed(sf::Mouse::Right))) {
        gererSouris(jeu);
    }
}

// Une action par touche : motifs (1 à 9), R, T, Espace, flèches et S.
void AffichageGraphique::gererClavier(sf::Keyboard::Key touche, Jeu& jeu) {
    if (touche >= sf::Keyboard::Num1 && touche <= sf::Keyboard::Num9) {
        // Les codes des touches Num1 à Num9 se suivent : on obtient 0 à 8.
        int index = touche - sf::Keyboard::Num1;
        if (index < motifs.taille()) {
            indexMotif = index;
            sf::Vector2i position = sf::Mouse::getPosition(fenetre);
            // La position de la souris en pixels est convertie en (ligne, colonne).
            motifs.getMotif(indexMotif).placer(jeu.modifierGrille(), position.y / tailleCellule,
                                               position.x / tailleCellule);
        }
    } else if (touche == sf::Keyboard::R) {
        // Règle suivante, en revenant à la première après la dernière.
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

// Clic gauche : la cellule devient vivante ; clic droit : elle devient morte.
void AffichageGraphique::gererSouris(Jeu& jeu) {
    sf::Vector2i position = sf::Mouse::getPosition(fenetre);
    // Division entière : on passe d'un pixel au numéro de case.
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

// Efface, dessine les cellules, puis affiche l'image d'un coup (SFML a aussi un double tampon).
void AffichageGraphique::dessinerGrille(const Grille& grille) {
    fenetre.clear(sf::Color(30, 30, 30));
    // Toutes les cellules dans un seul tableau de sommets : un seul appel à draw pour toute la grille.
    sf::VertexArray triangles(sf::Triangles);
    float cote = tailleCellule - 1.0f;
    for (int ligne = 0; ligne < grille.getLignes(); ligne++) {
        for (int colonne = 0; colonne < grille.getColonnes(); colonne++) {
            const Cellule& cellule = grille.getCellule(ligne, colonne);
            sf::Color couleur;
            // Blanc : cellule vivante ; orange : obstacle vivant ; rouge foncé : obstacle mort ; les mortes ne sont pas dessinées.
            if (cellule.estVivante() && cellule.estModifiable()) {
                couleur = sf::Color::White;
            } else if (cellule.estVivante()) {
                couleur = sf::Color(230, 140, 40);
            } else if (!cellule.estModifiable()) {
                couleur = sf::Color(120, 40, 40);
            } else {
                continue;
            }
            float x = static_cast<float>(colonne * tailleCellule);
            float y = static_cast<float>(ligne * tailleCellule);
            triangles.append(sf::Vertex(sf::Vector2f(x, y), couleur));
            triangles.append(sf::Vertex(sf::Vector2f(x + cote, y), couleur));
            triangles.append(sf::Vertex(sf::Vector2f(x + cote, y + cote), couleur));
            triangles.append(sf::Vertex(sf::Vector2f(x, y), couleur));
            triangles.append(sf::Vertex(sf::Vector2f(x + cote, y + cote), couleur));
            triangles.append(sf::Vertex(sf::Vector2f(x, y + cote), couleur));
        }
    }
    fenetre.draw(triangles);
    fenetre.display();
}

// Les informations (itération, cellules vivantes, règle, vitesse...) sont affichées dans le titre.
void AffichageGraphique::dessinerInfos(const Jeu& jeu) {
    std::string titre = "Jeu de la vie | Iteration " + std::to_string(jeu.getIteration()) + " | Vivantes " +
                        std::to_string(jeu.getGrille().compterVivantes()) + " | Regle " + jeu.getRegle().getNom() +
                        " | " + std::to_string(delaiMs) + " ms" + (torique ? " | Torique" : "") +
                        (enPause ? " | Pause" : "") +
                        (jeu.estTermine() ? " | Simulation terminee" : "");
    fenetre.setTitle(titre);
}
