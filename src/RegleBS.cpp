#include "RegleBS.hpp"
#include "EtatMort.hpp"
#include "EtatVivant.hpp"

// Découpe la notation : les chiffres après « B » donnent la naissance, ceux après « /S » la survie.
RegleBS::RegleBS(const std::string& notation) : nom(notation) {
    std::size_t separateur = notation.find('/');
    std::string partieNaissance = notation.substr(1, separateur - 1);
    std::string partieSurvie = notation.substr(separateur + 2);
    // chiffre - '0' convertit le caractère '3' en nombre 3.
    for (char chiffre : partieNaissance) {
        naissance.insert(chiffre - '0');
    }
    for (char chiffre : partieSurvie) {
        survie.insert(chiffre - '0');
    }
}

// Même principe que RegleConway, avec les ensembles lus dans la notation.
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
