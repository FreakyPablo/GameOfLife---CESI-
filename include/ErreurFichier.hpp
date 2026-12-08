#ifndef ERREUR_FICHIER_HPP
#define ERREUR_FICHIER_HPP

#include <stdexcept>
#include <string>

// Exception levée quand un fichier ne peut pas être lu ou écrit, ou qu'il est mal formé.
class ErreurFichier : public std::runtime_error {
public:
    explicit ErreurFichier(const std::string& message);
};

#endif
