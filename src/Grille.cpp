#include "Grille.hpp"
#include "VoisinageBorne.hpp"

Grille::Grille(int lignes, int colonnes)
    : lignes(lignes), colonnes(colonnes), cellules(lignes * colonnes), voisinage(std::make_shared<VoisinageBorne>()) {
}

int Grille::getLignes() const {
    return lignes;
}

int Grille::getColonnes() const {
    return colonnes;
}

const Cellule& Grille::getCellule(int ligne, int colonne) const {
    return cellules.at(ligne * colonnes + colonne);
}

Cellule& Grille::getCellule(int ligne, int colonne) {
    return cellules.at(ligne * colonnes + colonne);
}

int Grille::compterVoisinesVivantes(int ligne, int colonne) const {
    int nombre = 0;
    for (const std::pair<int, int>& position : voisinage->voisins(ligne, colonne, lignes, colonnes)) {
        if (getCellule(position.first, position.second).estVivante()) {
            nombre++;
        }
    }
    return nombre;
}

void Grille::setVoisinage(std::shared_ptr<Voisinage> nouveauVoisinage) {
    voisinage = nouveauVoisinage;
}

const Voisinage& Grille::getVoisinage() const {
    return *voisinage;
}

int Grille::compterVivantes() const {
    int nombre = 0;
    for (const Cellule& cellule : cellules) {
        if (cellule.estVivante()) {
            nombre++;
        }
    }
    return nombre;
}

bool Grille::operator==(const Grille& autre) const {
    if (lignes != autre.lignes || colonnes != autre.colonnes) {
        return false;
    }
    for (int ligne = 0; ligne < lignes; ligne++) {
        for (int colonne = 0; colonne < colonnes; colonne++) {
            if (getCellule(ligne, colonne).getEtat().getCode() != autre.getCellule(ligne, colonne).getEtat().getCode()) {
                return false;
            }
        }
    }
    return true;
}
