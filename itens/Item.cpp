#include "Item.h"
#include "TiposItem.h"

#include <map>
#include <ostream>
#include <sstream>

Item::Item(Tipo tipoItem, const std::string& nomeItem, char simboloItem, int valorItem)
    : tipo(tipoItem), nome(nomeItem), simbolo(simboloItem), valor(valorItem) {}

Item::Tipo Item::obtemTipo() const noexcept { return tipo; }
const std::string& Item::obtemNome() const noexcept { return nome; }
char Item::obtemSimbolo() const noexcept { return simbolo; }
int Item::obtemValor() const noexcept { return valor; }

std::string Item::descricao() const {
    std::ostringstream oss;
    oss << *this;
    return oss.str();
}

bool Item::operator==(const Item& outro) const noexcept {
    return tipo == outro.tipo;
}

bool Item::operator!=(const Item& outro) const noexcept {
    return !(*this == outro);
}

bool Item::materiaPrima() const noexcept { return false; }
Item* Item::transformaEm() const { return nullptr; }

const Item* Item::prototipo(Tipo tipoProcurado) noexcept {
    static const MinerioFerro ferro;
    static const SilicioBruto silicio;
    static const Gelo gelo;
    static const PlacaFerro placa;
    static const SilicioPuro silicioPuro;
    static const Agua agua;
    static const KitHabitat kit;
    static const std::map<Tipo, const Item*> prototipos{
        {Tipo::Ferro, &ferro}, {Tipo::Silicio, &silicio}, {Tipo::Gelo, &gelo},
        {Tipo::Placa, &placa}, {Tipo::SilicioPuro, &silicioPuro},
        {Tipo::Agua, &agua}, {Tipo::Kit, &kit},
    };

    const std::map<Tipo, const Item*>::const_iterator it = prototipos.find(tipoProcurado);
    return it != prototipos.end() ? it->second : nullptr;
}

Item* Item::cria(Tipo tipoPedido) {
    const Item* modelo = prototipo(tipoPedido);
    return modelo != nullptr ? modelo->clone() : nullptr;
}

std::ostream& operator<<(std::ostream& saida, const Item& item) {
    return saida << item.obtemNome() << " (" << item.obtemSimbolo()
                 << ", " << item.obtemValor() << " creditos)";
}
