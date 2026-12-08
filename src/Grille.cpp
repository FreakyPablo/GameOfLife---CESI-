#include "Grille.hpp"
#include "VoisinageBorne.hpp"

// Crée lignes x colonnes cellules mortes et un voisinage borné par défaut.
Grille::Grille(int lignes, int colonnes)
    : lignes(lignes), colonnes(colonnes), cellules(lignes * colonnes), voisinage(std::make_shared<VoisinageBorne>()) {
}

int Grille::getLignes() const {
    return lignes;
}

int Grille::getColonnes() const {
    return colonnes;
}

// La cellule (ligne, colonne) est à l'indice ligne * colonnes + colonne.
// at() vérifie l'indice et lève std::out_of_range s'il est en dehors du tableau.
const Cellule& Grille::getCellule(int ligne, int colonne) const {
    return cellules.at(ligne * colonnes + colonne);
}

Cellule& Grille::getCellule(int ligne, int colonne) {
    return cellules.at(ligne * colonnes + colonne);
}

// Demande au voisinage la liste des cases voisines, puis compte celles qui sont vivantes.
int Grille::compterVoisinesVivantes(int ligne, int colonne) const {
    int nombre = 0;
    for (const std::pair<int, int>& position : voisinage->voisins(ligne, colonne, lignes, colonnes)) {
        if (getCellule(position.first, position.second).estVivante()) {
            nombre++;
        }
    }
    return nombre;
}

// Change la façon de trouver les voisines (option --torique ou touche T).
void Grille::setVoisinage(std::shared_ptr<Voisinage> nouveauVoisinage) {
    voisinage = nouveauVoisinage;
}

const Voisinage& Grille::getVoisinage() const {
    return *voisinage;
}

// Nombre total de cellules vivantes (affiché en console et dans le titre de la fenêtre).
int Grille::compterVivantes() const {
    int nombre = 0;
    for (const Cellule& cellule : cellules) {
        if (cellule.estVivante()) {
            nombre++;
        }
    }
    return nombre;
}

// Sert à détecter qu'une grille ne change plus (stabilité) et à comparer les grilles dans les tests.
bool Grille::operator==(const Grille& autre) const {
    if (lignes != autre.lignes || colonnes != autre.colonnes) {
        return false;
    }
    for (int ligne = 0; ligne < lignes; ligne++) {
        for (int colonne = 0; colonne < colonnes; colonne++) {
            // On compare le code de l'état de chaque case.
            if (getCellule(ligne, colonne).getEtat().getCode() != autre.getCellule(ligne, colonne).getEtat().getCode()) {
                return false;
            }
        }
    }
    return true;
}
