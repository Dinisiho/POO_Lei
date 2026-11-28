#include "ItemGuardado.h"
#include <utility>

ItemGuardado::ItemGuardado(Item* novo) : item(novo) {}
ItemGuardado::ItemGuardado(Item::Tipo tipo) : item(Item::cria(tipo)) {}

ItemGuardado::ItemGuardado(const ItemGuardado& outro)
    : item(outro.item == nullptr ? nullptr : outro.item->clone()) {}

ItemGuardado::ItemGuardado(ItemGuardado&& outro) noexcept : item(outro.item) {
    outro.item = nullptr;
}

ItemGuardado& ItemGuardado::operator=(ItemGuardado outro) noexcept {
    std::swap(item, outro.item);
    return *this;
}

ItemGuardado::~ItemGuardado() { delete item; }

bool ItemGuardado::existe() const { return item != nullptr; }
const Item* ItemGuardado::operator->() const { return item; }
