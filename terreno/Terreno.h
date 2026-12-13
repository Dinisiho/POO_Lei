#ifndef TERRENO_H
#define TERRENO_H

#include "../itens/ItemGuardado.h"
#include <iosfwd>
#include <string>

class Terreno {
public:
    virtual ~Terreno() = default;
    virtual Terreno* clone() const = 0;
    static Terreno* cria(char tipo, int quantidade);

    virtual char obtemSimbolo() const noexcept = 0;

    virtual std::string descricao() const = 0;
    virtual bool permiteMaquina() const noexcept;
    virtual bool temRecurso() const noexcept;
    virtual ItemGuardado extrai();
    virtual bool esgotado() const noexcept;
};

std::ostream& operator<<(std::ostream& saida, const Terreno& terreno);

class Solo : public Terreno {
public:
    Terreno* clone() const override;
    char obtemSimbolo() const noexcept override;

    std::string descricao() const override;
};

class Cratera : public Terreno {
public:
    Terreno* clone() const override;
    char obtemSimbolo() const noexcept override;

    std::string descricao() const override;
    bool permiteMaquina() const noexcept override;
};

class Deposito : public Terreno {
public:
    Terreno* clone() const override;
    Deposito(char tipo, int qInicial) noexcept;

    char obtemSimbolo() const noexcept override;

    std::string descricao() const override;

    int obtemQuantidade() const noexcept;
    bool temRecurso() const noexcept override;
    ItemGuardado extrai() override;
    bool esgotado() const noexcept override;

private:
    char tipoRecurso;
    int qRestante;
};

#endif
