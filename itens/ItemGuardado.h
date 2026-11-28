#ifndef ITEM_GUARDADO_H
#define ITEM_GUARDADO_H

#include "Item.h"

// Proprietario de um item polimorfico; uma copia duplica o objeto concreto.
class ItemGuardado {
public:
    ItemGuardado() = default;
    explicit ItemGuardado(Item* novo);
    explicit ItemGuardado(Item::Tipo tipo);
    ItemGuardado(const ItemGuardado& outro);
    ItemGuardado(ItemGuardado&& outro) noexcept;
    ItemGuardado& operator=(ItemGuardado outro) noexcept;
    ~ItemGuardado();

    bool existe() const;
    const Item* operator->() const;

private:
    Item* item = nullptr;
};

#endif
