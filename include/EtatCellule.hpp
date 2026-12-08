#ifndef ETAT_CELLULE_HPP
#define ETAT_CELLULE_HPP

class EtatCellule {
public:
    virtual ~EtatCellule();
    virtual bool estVivante() const = 0;
    virtual bool estModifiable() const;
    virtual int getCode() const = 0;
};

#endif
