#ifndef JEU_HPP
#define JEU_HPP

#include <memory>

#include "Grille.hpp"
#include "RegleEvolution.hpp"

// Chef d'orchestre de la simulation. Il possède deux grilles (double tampon) : on lit la
// génération courante, on écrit la suivante dans l'autre grille, puis on les échange.
class Jeu {
public:
    Jeu(const Grille& grilleInitiale, std::unique_ptr<RegleEvolution> regle, int iterationMax);
    // Calcule une génération ; renvoie vrai si la grille a changé.
    bool iterer();
    // Vrai si la grille est stable ou si le nombre maximum d'itérations est atteint.
    bool estTermine() const;
    const Grille& getGrille() const;
    int getIteration() const;
    const RegleEvolution& getRegle() const;
    void setRegle(std::unique_ptr<RegleEvolution> nouvelleRegle);
    // Accès en écriture pour l'interface (poser un motif, dessiner).
    Grille& modifierGrille();

private:
    // Remplit grilleSuivante à partir de grilleCourante.
    void calculerGenerationSuivante();

    Grille grilleCourante;
    Grille grilleSuivante;
    // Le jeu est le seul propriétaire de sa règle.
    std::unique_ptr<RegleEvolution> regle;
    int iteration;
    int iterationMax;
    // Vrai quand la dernière itération n'a rien changé.
    bool stable;
};

#endif
