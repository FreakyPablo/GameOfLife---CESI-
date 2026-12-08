#ifndef ERREUR_FICHIER_HPP
#define ERREUR_FICHIER_HPP

#include <stdexcept>
#include <string>

class ErreurFichier : public std::runtime_error {
public:
    explicit ErreurFichier(const std::string& message);
};

#endif
