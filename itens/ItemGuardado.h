#ifndef ITEM_GUARDADO_H
#define ITEM_GUARDADO_H

#include "Item.h"
#include <iosfwd>

// Proprietario de um item polimorfico; uma copia duplica o objeto concreto.
class ItemGuardado {
public:
    ItemGuardado() = default;
    explicit ItemGuardado(Item* novo) noexcept;
    explicit ItemGuardado(Item::Tipo tipo);
    ItemGuardado(const ItemGuardado& outro);
    ItemGuardado(ItemGuardado&& outro) noexcept;
    ItemGuardado& operator=(ItemGuardado outro) noexcept;
    ~ItemGuardado();

    bool existe() const noexcept;
    explicit operator bool() const noexcept;
    const Item* operator->() const noexcept;
    const Item& operator*() const noexcept;

    bool operator==(const ItemGuardado& outro) const noexcept;
    bool operator!=(const ItemGuardado& outro) const noexcept;
    bool operator==(const Item& outro) const noexcept;
    bool operator!=(const Item& outro) const noexcept;

private:
    Item* item = nullptr;
};

std::ostream& operator<<(std::ostream& saida, const ItemGuardado& item);

#endif
