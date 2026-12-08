#include "RegleBS.hpp"
#include "EtatMort.hpp"
#include "EtatVivant.hpp"

RegleBS::RegleBS(const std::string& notation) : nom(notation) {
    std::size_t separateur = notation.find('/');
    std::string partieNaissance = notation.substr(1, separateur - 1);
    std::string partieSurvie = notation.substr(separateur + 2);
    for (char chiffre : partieNaissance) {
        naissance.insert(chiffre - '0');
    }
    for (char chiffre : partieSurvie) {
        survie.insert(chiffre - '0');
    }
}

const EtatCellule& RegleBS::calculerEtat(const EtatCellule& etatActuel, int nbVoisines) const {
    if (etatActuel.estVivante()) {
        if (survie.count(nbVoisines) > 0) {
            return EtatVivant::instance();
        }
        return EtatMort::instance();
    }
    if (naissance.count(nbVoisines) > 0) {
        return EtatVivant::instance();
    }
    return EtatMort::instance();
}

std::string RegleBS::getNom() const {
    return nom;
}
