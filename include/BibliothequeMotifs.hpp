#ifndef BIBLIOTHEQUE_MOTIFS_HPP
#define BIBLIOTHEQUE_MOTIFS_HPP

#include <string>
#include <vector>

#include "Motif.hpp"

// Ensemble des motifs chargés depuis le dossier motifs/, associés aux touches 1 à 9.
class BibliothequeMotifs {
public:
    void chargerDossier(const std::string& chemin);
    void ajouter(const Motif& motif);
    const Motif& getMotif(int index) const;
    int taille() const;

private:
    std::vector<Motif> motifs;
};

#endif
