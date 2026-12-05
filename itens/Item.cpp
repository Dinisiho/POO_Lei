#include "Item.h"
#include "TiposItem.h"

#include <map>

Item::Item(Tipo tipo, const std::string& nome, char simbolo, int valor)
    : tipo(tipo), nome(nome), simbolo(simbolo), valor(valor) {}

Item::Tipo Item::obtemTipo() const { return tipo; }
const std::string& Item::obtemNome() const { return nome; }
char Item::obtemSimbolo() const { return simbolo; }
int Item::obtemValor() const { return valor; }

std::string Item::descricao() const {
    return nome + " (" + simbolo + ", " + std::to_string(valor) + " creditos)";
}

bool Item::materiaPrima() const { return false; }
Item* Item::transformaEm() const { return nullptr; }

Item* Item::cria(Tipo tipo) {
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

    const std::map<Tipo, const Item*>::const_iterator it = prototipos.find(tipo);
    return it != prototipos.end() ? it->second->clone() : nullptr;
}
