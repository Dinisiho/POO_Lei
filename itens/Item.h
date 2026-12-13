#ifndef ITEM_H
#define ITEM_H

#include <iosfwd>
#include <span>
#include <string>

class Item {
public:
    virtual ~Item() = default;
    virtual Item* clone() const = 0;
    virtual bool materiaPrima() const noexcept;
    virtual Item* transformaEm() const;
    const std::string& obtemNome() const noexcept;
    char obtemSimbolo() const noexcept;
    int obtemValor() const noexcept;
    std::string descricao() const;

    bool operator==(const Item& outro) const noexcept;
    bool operator!=(const Item& outro) const noexcept;

    static std::span<const Item* const> modelos() noexcept;

protected:
    Item(const std::string& nome, char simbolo, int valor);

private:
    std::string nome;
    char simbolo;
    int valor;
};

std::ostream& operator<<(std::ostream& saida, const Item& item);

#endif
