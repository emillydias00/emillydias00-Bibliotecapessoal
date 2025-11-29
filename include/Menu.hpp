#ifndef MENU_HPP
#define MENU_HPP

#include "Acervo.hpp"
#include <string>

class Menu {
public:
    Menu(Acervo& acervo);
    void executar();

private:
    Acervo& acervo_;
    int lerInt(const std::string& prompt);
    std::string lerLinha(const std::string& prompt);

    void opcaoCadastrar();
    void opcaoListar();
    void opcaoBuscar();
    void opcaoEditar();
    void opcaoRemover();
    void opcaoAtualizarStatus();
};

#endif // MENU_HPP
