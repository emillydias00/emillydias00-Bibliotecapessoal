#ifndef ENTIDADE_HPP
#define ENTIDADE_HPP

class Entidade {
public:
    virtual ~Entidade() {}
    virtual void imprimirResumo() const = 0;
};

#endif // ENTIDADE_HPP
