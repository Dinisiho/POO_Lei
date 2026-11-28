#include "Item.h"
#include "TiposItem.h"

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
    switch (tipo) {
        case Tipo::Ferro: return new MinerioFerro();
        case Tipo::Silicio: return new SilicioBruto();
        case Tipo::Gelo: return new Gelo();
        case Tipo::Placa: return new PlacaFerro();
        case Tipo::SilicioPuro: return new SilicioPuro();
        case Tipo::Agua: return new Agua();
        case Tipo::Kit: return new KitHabitat();
        default: return nullptr;
    }
}
