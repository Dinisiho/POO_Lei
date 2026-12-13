#ifndef ITEM_H
#define ITEM_H

#include <iosfwd>
#include <string>

class Item {
public:
    enum class Tipo { Vazio, Ferro, Silicio, Gelo, Placa, SilicioPuro, Agua, Kit, Total };

    virtual ~Item() = default;
    virtual Item* clone() const = 0;
    virtual bool materiaPrima() const noexcept;
    virtual Item* transformaEm() const;
    Tipo obtemTipo() const noexcept;
    const std::string& obtemNome() const noexcept;
    char obtemSimbolo() const noexcept;
    int obtemValor() const noexcept;
    std::string descricao() const;

    bool operator==(const Item& outro) const noexcept;
    bool operator!=(const Item& outro) const noexcept;

    static const Item* prototipo(Tipo tipo) noexcept;
    static Item* cria(Tipo tipo);

protected:
    Item(Tipo tipo, const std::string& nome, char simbolo, int valor);

private:
    Tipo tipo;
    std::string nome;
    char simbolo;
    int valor;
};

std::ostream& operator<<(std::ostream& saida, const Item& item);

#endif
