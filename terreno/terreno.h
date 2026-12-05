#ifndef TERRENO_H
#define TERRENO_H

#include "../itens/ItemGuardado.h"
#include <string>

class Terreno {
public:
    virtual ~Terreno() = default;
    virtual Terreno* clone() const = 0;
    static Terreno* cria(char tipo, int quantidade);

    virtual char obterChar() const = 0;

    virtual std::string descricao() const = 0;
    virtual bool permiteMaquina() const;
    virtual ItemGuardado extrai();
    virtual bool esgotado() const;
};

class Solo : public Terreno {
public:
    Terreno* clone() const override;
    char obterChar() const override;

    std::string descricao() const override;
};

class Cratera : public Terreno {
public:
    Terreno* clone() const override;
    char obterChar() const override;

    std::string descricao() const override;
    bool permiteMaquina() const override;
};

class Deposito : public Terreno {
public:
    Terreno* clone() const override;
    Deposito(char tipo, int qInicial);

    char obterChar() const override;

    std::string descricao() const override;

    int obtemQuantidade() const;
    ItemGuardado extrai() override;
    bool esgotado() const override;

private:
    char tipoRecurso;
    int qRestante;
};

#endif
