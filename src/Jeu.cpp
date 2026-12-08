#include "Jeu.hpp"

#include <utility>

Jeu::Jeu(const Grille& grilleInitiale, std::unique_ptr<RegleEvolution> regle, int iterationMax)
    : grilleCourante(grilleInitiale),
      grilleSuivante(grilleInitiale),
      regle(std::move(regle)),
      iteration(0),
      iterationMax(iterationMax),
      stable(false) {
}

bool Jeu::iterer() {
    grilleSuivante = grilleCourante;
    calculerGenerationSuivante();
    stable = grilleSuivante == grilleCourante;
    std::swap(grilleCourante, grilleSuivante);
    iteration++;
    return !stable;
}

bool Jeu::estTermine() const {
    return stable || iteration > iterationMax;
}

const Grille& Jeu::getGrille() const {
    return grilleCourante;
}

int Jeu::getIteration() const {
    return iteration;
}

const RegleEvolution& Jeu::getRegle() const {
    return *regle;
}

void Jeu::setRegle(std::unique_ptr<RegleEvolution> nouvelleRegle) {
    regle = std::move(nouvelleRegle);
}

Grille& Jeu::modifierGrille() {
    stable = false;
    return grilleCourante;
}

void Jeu::calculerGenerationSuivante() {
    for (int ligne = 0; ligne < grilleCourante.getLignes(); ligne++) {
        for (int colonne = 0; colonne < grilleCourante.getColonnes(); colonne++) {
            const Cellule& cellule = grilleCourante.getCellule(ligne, colonne);
            int nbVoisines = grilleCourante.compterVoisinesVivantes(ligne, colonne);
            const EtatCellule& nouvelEtat = regle->calculerEtat(cellule.getEtat(), nbVoisines);
            grilleSuivante.getCellule(ligne, colonne).setEtat(nouvelEtat);
        }
    }
}
