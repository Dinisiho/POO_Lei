#include "Posicao.h"
#include "../maquinas/Maquina.h"
#include "../terreno/Terreno.h"

#include <utility>

Posicao::Posicao(char tipoTerreno, int quantidade)
    : terreno(Terreno::cria(tipoTerreno, quantidade)) {}

Posicao::Posicao(const Posicao& outra)
    : terreno(outra.terreno != nullptr ? outra.terreno->clone() : nullptr) {
    try {
        if (outra.maquina != nullptr) maquina = outra.maquina->clone();
    } catch (...) {
        delete terreno;
        throw;
    }
}

Posicao::Posicao(Posicao&& outra) noexcept
    : terreno(outra.terreno), maquina(outra.maquina) {
    outra.terreno = nullptr;
    outra.maquina = nullptr;
}

Posicao& Posicao::operator=(Posicao outra) noexcept {
    std::swap(terreno, outra.terreno);
    std::swap(maquina, outra.maquina);
    return *this;
}

Posicao::~Posicao() {
    delete maquina;
    delete terreno;
}

const Terreno& Posicao::obtemTerreno() const noexcept {
    return *terreno;
}

Maquina* Posicao::obtemMaquina() noexcept { return maquina; }
const Maquina* Posicao::obtemMaquina() const noexcept { return maquina; }

bool Posicao::instalaMaquina(Maquina* nova) noexcept {
    if (nova == nullptr || terreno == nullptr || maquina != nullptr || !terreno->permiteMaquina())
        return false;
    maquina = nova;
    return true;
}

void Posicao::preparaInstante(long long instante, std::mt19937& gerador,
                             std::string& evento) {
    if (maquina != nullptr)
        maquina->preparaInstante(*terreno, instante, gerador, evento);
}

void Posicao::removeMaquina() noexcept {
    delete maquina;
    maquina = nullptr;
}

bool Posicao::transformaDepositoEsgotado() {
    if (terreno == nullptr || !terreno->esgotado()) return false;
    Terreno* solo = new Solo();
    delete terreno;
    terreno = solo;
    return true;
}
