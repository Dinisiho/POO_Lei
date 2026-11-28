#include "Silo.h"
#include "../settings/Settings.h"

#include <ostream>

Silo::Silo(char direcao) : Maquina("Silo", 'S', Settings::silo_custo, direcao) {}

Silo::Silo(const Silo& outro)
    : Maquina(outro), probabilidadePerda(outro.probabilidadePerda) {
    try {
        for (const No* no = outro.primeiro; no != nullptr; no = no->seguinte) {
            recebe(no->item, no->instanteEntrada);
        }
    } catch (...) {
        while (primeiro != nullptr) removeSaida();
        throw;
    }
}

Maquina* Silo::clone() const { return new Silo(*this); }

Silo::~Silo() {
    while (primeiro != nullptr) removeSaida();
}

bool Silo::recebe(const ItemGuardado& item, long long instante) {
    if (!item.existe()) return false;
    No* novo = new No{item, instante, nullptr};
    if (ultimo == nullptr) primeiro = novo;
    else ultimo->seguinte = novo;
    ultimo = novo;
    ++quantidade;
    return true;
}

ItemGuardado Silo::obtemSaida(long long instante) const {
    if (primeiro == nullptr || primeiro->instanteEntrada >= instante) return {};
    return primeiro->item;
}

void Silo::removeSaida() {
    No* retirado = primeiro;
    primeiro = primeiro->seguinte;
    if (primeiro == nullptr) ultimo = nullptr;
    delete retirado;
    --quantidade;
}

void Silo::preparaInstante(Terreno&, long long instante,
                           std::mt19937& gerador, std::string& evento) {
    const ItemGuardado item = obtemSaida(instante);
    if (!item.existe()) return;
    if (!perdeItem(probabilidadePerda, gerador)) return;
    evento = std::string("Perdeu ") + item->obtemNome();
    removeSaida();
}

void Silo::descreveConteudo(std::ostream& saida, bool detalhe) const {
    saida << quantidade << " item(ns)";
    if (!detalhe && primeiro != nullptr) saida << ", mais antigo: " << primeiro->item->obtemNome();
    if (detalhe) {
        saida << " | perda por instante: " << probabilidadePerda << '%';
        for (const No* no = primeiro; no != nullptr; no = no->seguinte) {
            saida << " | " << no->item->descricao();
        }
    }
}

int Silo::obtemCustoMelhoria() const {
    return probabilidadePerda > 0 && Settings::silo_melhoria_reducao_prob > 0
        ? Settings::silo_melhoria_custo : -1;
}

void Silo::melhora() {
    if (obtemCustoMelhoria() < 0) return;
    probabilidadePerda -= Settings::silo_melhoria_reducao_prob;
    if (probabilidadePerda < 0) probabilidadePerda = 0;
}
