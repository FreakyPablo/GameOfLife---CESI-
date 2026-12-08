#include "ErreurFichier.hpp"

// Le message est transmis à std::runtime_error : what() le renverra.
ErreurFichier::ErreurFichier(const std::string& message) : std::runtime_error(message) {
}
