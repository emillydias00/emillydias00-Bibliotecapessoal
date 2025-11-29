#include "../include/Acervo.hpp"
#include "../include/Validador.hpp"
#include "../include/ExcecaoSistema.hpp"
#include <algorithm>
#include <cctype>

Acervo::Acervo() : proximoId_(1) {}

int Acervo::adicionarLivro(const std::string& titulo, const std::string& autor) {
    Validador::validarStringNaoVazia(titulo, "Titulo");
    Validador::validarStringNaoVazia(autor, "Autor");

    Livro l;
    l.setId(proximoId_++);
    l.setTitulo(titulo);
    l.setAutor(autor);
    livros_.push_back(l);
    return l.getId();
}

int Acervo::encontrarIndicePorId(int id) const {
    for (size_t i = 0; i < livros_.size(); ++i) {
        if (livros_[i].getId() == id) return (int)i;
    }
    return -1;
}

bool Acervo::removerPorId(int id) {
    int idx = encontrarIndicePorId(id);
    if (idx == -1) return false;
    livros_.erase(livros_.begin() + idx);
    return true;
}

bool Acervo::editarPorId(int id, const std::string& novoTitulo, const std::string& novoAutor) {
    int idx = encontrarIndicePorId(id);
    if (idx == -1) return false;
    livros_[idx].setTitulo(novoTitulo);
    livros_[idx].setAutor(novoAutor);
    return true;
}

bool Acervo::atualizarStatus(int id, const std::string& status) {
    int idx = encontrarIndicePorId(id);
    if (idx == -1) return false;
    livros_[idx].setStatus(status);
    return true;
}

Livro* Acervo::buscarPorId(int id) {
    int idx = encontrarIndicePorId(id);
    if (idx == -1) return NULL;
    return &livros_[idx];
}

std::vector<Livro> Acervo::buscar(const std::string& termo) const {
    std::vector<Livro> res;
    std::string t = termo;
    for (size_t i = 0; i < t.size(); ++i) t[i] = (char)std::tolower((unsigned char)t[i]);

    for (size_t i = 0; i < livros_.size(); ++i) {
        std::string ti = livros_[i].getTitulo();
        std::string au = livros_[i].getAutor();
        for (size_t j = 0; j < ti.size(); ++j) ti[j] = (char)std::tolower((unsigned char)ti[j]);
        for (size_t j = 0; j < au.size(); ++j) au[j] = (char)std::tolower((unsigned char)au[j]);
        if (t.empty() || ti.find(t) != std::string::npos || au.find(t) != std::string::npos) {
            res.push_back(livros_[i]);
        }
    }
    return res;
}

std::vector<Livro> Acervo::listarTodos() const { return livros_; }

std::vector<Livro> Acervo::listarPorStatus(const std::string& status) const {
    std::vector<Livro> res;
    for (size_t i = 0; i < livros_.size(); ++i) if (livros_[i].getStatus() == status) res.push_back(livros_[i]);
    return res;
}

size_t Acervo::contar() const { return livros_.size(); }
