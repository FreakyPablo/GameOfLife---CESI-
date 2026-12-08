#ifndef ETAT_CELLULE_HPP
#define ETAT_CELLULE_HPP

// Classe abstraite qui représente l'état d'une cellule (vivante, morte, obstacle...).
// Chaque état concret en hérite : c'est le polymorphisme d'héritage demandé par le sujet.
class EtatCellule {
public:
    // Destructeur virtuel : détruire un état par un pointeur EtatCellule appelle le bon destructeur.
    virtual ~EtatCellule();
    // Vrai si la cellule compte comme vivante (pour l'affichage et le comptage des voisines).
    virtual bool estVivante() const = 0;
    // Vrai par défaut ; les obstacles renvoient faux et ne changent donc jamais.
    virtual bool estModifiable() const;
    // Code écrit dans les fichiers : 0 mort, 1 vivant, 2 obstacle vivant, 3 obstacle mort.
    virtual int getCode() const = 0;
};

#endif
