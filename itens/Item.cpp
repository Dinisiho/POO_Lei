#include "Item.h"
#include "TiposItem.h"

#include <array>
#include <ostream>
#include <sstream>

Item::Item(const std::string& nomeItem, char simboloItem, int valorItem)
    : nome(nomeItem), simbolo(simboloItem), valor(valorItem) {}

const std::string& Item::obtemNome() const noexcept { return nome; }
char Item::obtemSimbolo() const noexcept { return simbolo; }
int Item::obtemValor() const noexcept { return valor; }

std::string Item::descricao() const {
    std::ostringstream oss;
    oss << *this;
    return oss.str();
}

bool Item::operator==(const Item& outro) const noexcept {
    return nome == outro.nome;
}

bool Item::operator!=(const Item& outro) const noexcept {
    return !(*this == outro);
}

bool Item::materiaPrima() const noexcept { return false; }
Item* Item::transformaEm() const { return nullptr; }

std::span<const Item* const> Item::modelos() noexcept {
    static const MinerioFerro ferro;
    static const SilicioBruto silicio;
    static const Gelo gelo;
    static const PlacaFerro placa;
    static const SilicioPuro silicioPuro;
    static const Agua agua;
    static const KitHabitat kit;
    static const std::array<const Item*, 7> lista{
        &ferro, &silicio, &gelo, &placa, &silicioPuro, &agua, &kit
    };
    return lista;
}

std::ostream& operator<<(std::ostream& saida, const Item& item) {
    return saida << item.obtemNome() << " (" << item.obtemSimbolo()
                 << ", " << item.obtemValor() << " creditos)";
}
