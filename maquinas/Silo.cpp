#include "Silo.h"
#include "../settings/Settings.h"

#include <ostream>
#include <utility>

Silo::Silo(char direcao) : Maquina("Silo", 'S', Settings::silo_custo, direcao) {}

Silo::Silo(const Silo& outro)
    : Maquina(outro), probabilidadePerda(outro.probabilidadePerda),
      quantidade(outro.quantidade) {
    if (quantidade == 0) return;
    entradas = new Entrada[quantidade];
    try {
        for (long long i = 0; i < quantidade; ++i) {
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
    if (!item.existe()) return false;
    Entrada novaEntrada{item, instante};
    Entrada* novasEntradas = new Entrada[quantidade + 1];
    for (long long i = 0; i < quantidade; ++i) {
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
    const long long novaQuantidade = quantidade - 1;
    Entrada* novasEntradas = novaQuantidade == 0 ? nullptr : new Entrada[novaQuantidade];
    for (long long i = 0; i < novaQuantidade; ++i) {
        novasEntradas[i] = std::move(entradas[i + 1]);
    }
    delete[] entradas;
    entradas = novasEntradas;
    quantidade = novaQuantidade;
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
    if (!detalhe && quantidade > 0) saida << ", mais antigo: " << entradas[0].item->obtemNome();
    if (detalhe) {
        saida << " | perda por instante: " << probabilidadePerda << '%';
        for (long long i = 0; i < quantidade; ++i) {
            saida << " | " << entradas[i].item->descricao();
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
