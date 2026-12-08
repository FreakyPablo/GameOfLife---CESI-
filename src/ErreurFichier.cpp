#include "ErreurFichier.hpp"

ErreurFichier::ErreurFichier(const std::string& message) : std::runtime_error(message) {
}
