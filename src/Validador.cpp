#include "../include/Validador.hpp"
#include "../include/ExcecaoSistema.hpp"

namespace Validador {

void validarStringNaoVazia(const std::string& s, const std::string& campo) {
    if (s.empty()) {
        throw ExcecaoSistema(campo + " nao pode ser vazio");
    }
}

} // namespace Validador
