#ifndef ITEM_H
#define ITEM_H

#include <string>

class Item {
public:
    enum class Tipo { Vazio, Ferro, Silicio, Gelo, Placa, SilicioPuro, Agua, Kit, Total };

    virtual ~Item() = default;
    virtual Item* clone() const = 0;
    virtual bool materiaPrima() const;
    virtual Item* transformaEm() const;
    Tipo obtemTipo() const;
    const std::string& obtemNome() const;
    char obtemSimbolo() const;
    int obtemValor() const;
    std::string descricao() const;

    static Item* cria(Tipo tipo);

protected:
    Item(Tipo tipo, const std::string& nome, char simbolo, int valor);

private:
    Tipo tipo;
    std::string nome;
    char simbolo;
    int valor;
};

#endif
