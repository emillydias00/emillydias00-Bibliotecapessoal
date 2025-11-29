#include "../include/Menu.hpp"
#include "../include/Validador.hpp"
#include <iostream>
#include <sstream>
#include <vector>

Menu::Menu(Acervo& acervo) : acervo_(acervo) {}

int Menu::lerInt(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string linha;
        if (!std::getline(std::cin, linha)) return 0;
        std::istringstream iss(linha);
        int v;
        if (iss >> v) return v;
        std::cout << "Entrada invalida. Digite um numero.\n";
    }
}

std::string Menu::lerLinha(const std::string& prompt) {
    std::cout << prompt;
    std::string linha;
    std::getline(std::cin, linha);
    return linha;
}

void Menu::executar() {
    bool sair = false;
    while (!sair) {
        std::cout << "\n=== Biblioteca Pessoal ===\n"
                  << "1 - Cadastrar livro\n"
                  << "2 - Listar todos\n"
                  << "3 - Buscar (titulo/autor)\n"
                  << "4 - Editar livro\n"
                  << "5 - Remover livro\n"
                  << "6 - Atualizar status\n"
                  << "0 - Sair\n";
        int opc = lerInt("Opcao: ");
        switch (opc) {
            case 0: sair = true; break;
            case 1: opcaoCadastrar(); break;
            case 2: opcaoListar(); break;
            case 3: opcaoBuscar(); break;
            case 4: opcaoEditar(); break;
            case 5: opcaoRemover(); break;
            case 6: opcaoAtualizarStatus(); break;
            default: std::cout << "Opcao invalida\n"; break;
        }
    }
}

void Menu::opcaoCadastrar() {
    std::string t = lerLinha("Titulo: ");
    std::string a = lerLinha("Autor: ");
    int id = acervo_.adicionarLivro(t, a);
    std::cout << "Cadastrado com ID: " << id << "\n";
}

void Menu::opcaoListar() {
    std::vector<Livro> v = acervo_.listarTodos();
    if (v.empty()) { std::cout << "Acervo vazio\n"; return; }
    for (size_t i = 0; i < v.size(); ++i) v[i].imprimirResumo();
}

void Menu::opcaoBuscar() {
    std::string termo = lerLinha("Termo (vazio = todos): ");
    std::vector<Livro> res = acervo_.buscar(termo);
    if (res.empty()) { std::cout << "Nenhum resultado\n"; return; }
    for (size_t i = 0; i < res.size(); ++i) res[i].imprimirResumo();
}

void Menu::opcaoEditar() {
    int id = lerInt("ID: ");
    std::string nt = lerLinha("Novo titulo: ");
    std::string na = lerLinha("Novo autor: ");
    if (acervo_.editarPorId(id, nt, na)) std::cout << "Atualizado\n"; else std::cout << "ID nao encontrado\n";
}

void Menu::opcaoRemover() {
    int id = lerInt("ID: ");
    if (acervo_.removerPorId(id)) std::cout << "Removido\n"; else std::cout << "ID nao encontrado\n";
}

void Menu::opcaoAtualizarStatus() {
    int id = lerInt("ID: ");
    std::string s = lerLinha("Status (nao iniciado / lendo / lido): ");
    if (acervo_.atualizarStatus(id, s)) std::cout << "Status atualizado\n"; else std::cout << "ID nao encontrado\n";
}
