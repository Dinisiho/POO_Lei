#include "Posicao.h"
#include "../maquinas/Maquina.h"
#include "../terreno/terreno.h"

namespace {
    Terreno* criaTerreno(char tipo, int quantidade) {
        switch (tipo) {
            case '#': return new Cratera();
            case '%':
            case '$':
            case '~': return new Deposito(tipo, quantidade);
            default: return new Solo();
        }
    }
}

Posicao::Posicao(char tipoTerreno, int quantidade)
    : terreno(criaTerreno(tipoTerreno, quantidade)) {}

Posicao::Posicao(const Posicao& outra)
    : terreno(outra.terreno->clone()) {
    try {
        if (outra.maquina != nullptr) maquina = outra.maquina->clone();
    } catch (...) {
        delete terreno;
        throw;
    }
}

Posicao::~Posicao() {
    delete maquina;
    delete terreno;
}

const Terreno& Posicao::obtemTerreno() const {
    return *terreno;
}

Maquina* Posicao::obtemMaquina() { return maquina; }
const Maquina* Posicao::obtemMaquina() const { return maquina; }

bool Posicao::instalaMaquina(Maquina* nova) {
    if (nova == nullptr || maquina != nullptr || !terreno->permiteMaquina())
        return false;
    maquina = nova;
    return true;
}

void Posicao::preparaInstante(long long instante, std::mt19937& gerador,
                             std::string& evento) {
    if (maquina != nullptr)
        maquina->preparaInstante(*terreno, instante, gerador, evento);
}

void Posicao::removeMaquina() {
    delete maquina;
    maquina = nullptr;
}

bool Posicao::transformaDepositoEsgotado() {
    if (!terreno->esgotado()) return false;
    Terreno* solo = new Solo();
    delete terreno;
    terreno = solo;
    return true;
}
