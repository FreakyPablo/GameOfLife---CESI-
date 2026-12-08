#include "Jeu.hpp"

#include <utility>

// Copie la grille initiale dans les deux grilles (même taille, même voisinage)
// et prend possession de la règle.
Jeu::Jeu(const Grille& grilleInitiale, std::unique_ptr<RegleEvolution> regle, int iterationMax)
    : grilleCourante(grilleInitiale),
      grilleSuivante(grilleInitiale),
      // std::move transfère la propriété du unique_ptr au jeu.
      regle(std::move(regle)),
      iteration(0),
      iterationMax(iterationMax),
      stable(false) {
}

// Une génération : calcul, détection de la stabilité, puis échange des grilles.
bool Jeu::iterer() {
    // Si l'utilisateur a changé le voisinage (touche T), les deux grilles ne le partagent plus.
    if (&grilleSuivante.getVoisinage() != &grilleCourante.getVoisinage()) {
        // Recopie la grille courante (taille, cellules et voisinage) dans la grille suivante.
        grilleSuivante = grilleCourante;
    }
    calculerGenerationSuivante();
    // Si rien n'a changé, l'automate est stable.
    stable = grilleSuivante == grilleCourante;
    // Échange des deux grilles : les tableaux internes sont échangés, aucune cellule n'est copiée.
    std::swap(grilleCourante, grilleSuivante);
    iteration++;
    return !stable;
}

// Arrêt : grille stable, ou nombre maximum d'itérations atteint.
bool Jeu::estTermine() const {
    return stable || iteration >= iterationMax;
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

// L'utilisateur va modifier la grille : elle n'est plus considérée comme stable.
Grille& Jeu::modifierGrille() {
    stable = false;
    return grilleCourante;
}

// Pour chaque cellule, on lit la grille courante (génération t) et on écrit la grille suivante (t+1).
// La grille courante n'est jamais modifiée pendant ce calcul : c'est le principe du double tampon.
void Jeu::calculerGenerationSuivante() {
    for (int ligne = 0; ligne < grilleCourante.getLignes(); ligne++) {
        for (int colonne = 0; colonne < grilleCourante.getColonnes(); colonne++) {
            const Cellule& cellule = grilleCourante.getCellule(ligne, colonne);
            // Un obstacle ne change jamais : la règle ne lui est pas appliquée.
            if (!cellule.estModifiable()) {
                grilleSuivante.getCellule(ligne, colonne).setEtat(cellule.getEtat());
                continue;
            }
            int nbVoisines = grilleCourante.compterVoisinesVivantes(ligne, colonne);
            // Appel polymorphe : c'est la règle concrète (Conway, BS...) qui décide.
            const EtatCellule& nouvelEtat = regle->calculerEtat(cellule.getEtat(), nbVoisines);
            grilleSuivante.getCellule(ligne, colonne).setEtat(nouvelEtat);
        }
    }
}
