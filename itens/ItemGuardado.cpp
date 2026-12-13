#include "ItemGuardado.h"
#include <ostream>
#include <utility>

ItemGuardado::ItemGuardado(Item* novo) noexcept : item(novo) {}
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

bool ItemGuardado::existe() const noexcept { return item != nullptr; }
ItemGuardado::operator bool() const noexcept { return existe(); }
const Item* ItemGuardado::operator->() const noexcept { return item; }
const Item& ItemGuardado::operator*() const noexcept { return *item; }

bool ItemGuardado::operator==(const ItemGuardado& outro) const noexcept {
    if (item == nullptr || outro.item == nullptr) return item == outro.item;
    return *item == *outro.item;
}

bool ItemGuardado::operator!=(const ItemGuardado& outro) const noexcept {
    return !(*this == outro);
}

bool ItemGuardado::operator==(const Item& outro) const noexcept {
    return item != nullptr && *item == outro;
}

bool ItemGuardado::operator!=(const Item& outro) const noexcept {
    return !(*this == outro);
}

std::ostream& operator<<(std::ostream& saida, const ItemGuardado& item) {
    if (!item) return saida << "vazio";
    return saida << *item;
}
