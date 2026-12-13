#include "Silo.h"
#include "../settings/Settings.h"

#include <ostream>
#include <utility>

Silo::Silo(char direcaoInicial)
    : Maquina("Silo", 'S', Settings::silo_custo, direcaoInicial),
      probabilidadePerda(Settings::silo_prob_perda) {}

Silo::Silo(const Silo& outro)
    : Maquina(outro), probabilidadePerda(outro.probabilidadePerda),
      quantidade(outro.quantidade) {
    if (quantidade == 0) return;
    entradas = new Entrada[quantidade];
    try {
        for (std::size_t i = 0; i < quantidade; ++i) {
            entradas[i] = outro.entradas[i];
        }
    } catch (...) {
        delete[] entradas;
        throw;
    }
}

Maquina* Silo::clone() const { return new Silo(*this); }

Silo::~Silo() {
    delete[] entradas;
}

bool Silo::recebe(const ItemGuardado& item, long long instante) {
    if (!item) return false;
    Entrada novaEntrada{item, instante};
    Entrada* novasEntradas = new Entrada[quantidade + 1];
    for (std::size_t i = 0; i < quantidade; ++i) {
        novasEntradas[i] = std::move(entradas[i]);
    }
    novasEntradas[quantidade] = std::move(novaEntrada);
    delete[] entradas;
    entradas = novasEntradas;
    ++quantidade;
    return true;
}

ItemGuardado Silo::obtemSaida(long long instante) const {
    if (quantidade == 0 || entradas[0].instanteEntrada >= instante) return {};
    return entradas[0].item;
}

void Silo::removeSaida() {
    if (quantidade == 0) return;
    const std::size_t novaQuantidade = quantidade - 1;
    Entrada* novasEntradas = novaQuantidade == 0 ? nullptr : new Entrada[novaQuantidade];
    for (std::size_t i = 0; i < novaQuantidade; ++i) {
        novasEntradas[i] = std::move(entradas[i + 1]);
    }
    delete[] entradas;
    entradas = novasEntradas;
    quantidade = novaQuantidade;
}

void Silo::preparaInstante(Terreno&, long long instante,
                           std::mt19937& gerador, std::string& evento) {
    const ItemGuardado item = obtemSaida(instante);
    if (!item) return;
    if (!perdeItem(probabilidadePerda, gerador)) return;
    evento = std::string("Perdeu ") + item->obtemNome();
    removeSaida();
}

void Silo::descreveConteudo(std::ostream& saida, bool detalhe) const {
    saida << quantidade << " item(ns)";
    if (!detalhe && quantidade > 0) saida << ", mais antigo: " << entradas[0].item->obtemNome();
    if (detalhe) {
        saida << " | perda por instante: " << probabilidadePerda << '%';
        for (std::size_t i = 0; i < quantidade; ++i) {
            saida << " | " << entradas[i].item;
        }
    }
}

int Silo::obtemCustoMelhoria() const noexcept {
    return custoMelhoriaProbabilidade(
        probabilidadePerda, Settings::silo_melhoria_reducao_prob, Settings::silo_melhoria_custo);
}

void Silo::melhora() {
    aplicaMelhoriaProbabilidade(probabilidadePerda, Settings::silo_melhoria_reducao_prob);
}
