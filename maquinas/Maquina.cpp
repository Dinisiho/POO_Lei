#include "Maquina.h"
#include "Silo.h"
#include "TiposMaquina.h"
#include "../settings/Settings.h"

#include <map>
#include <ostream>

namespace {
    struct Direcao {
        char codigo;
        int deltaLinha;
        int deltaColuna;
        char seta;
    };

    const Direcao* procuraDirecao(char codigo) {
        static const Direcao direcoes[] = {
            {'c', -1, 0, '^'},
            {'b', 1, 0, 'v'},
            {'e', 0, -1, '<'},
            {'d', 0, 1, '>'},
        };
        for (const Direcao& direcao : direcoes) {
            if (direcao.codigo == codigo) return &direcao;
        }
        return nullptr;
    }
}

Maquina::Maquina(const std::string& nome, char simbolo, int custo, char direcao)
    : nome(nome), simbolo(simbolo), custo(custo), direcao(direcao) {}

Maquina::Maquina(const Maquina& outra)
    : nome(outra.nome), simbolo(outra.simbolo),
      custo(outra.custo), direcao(outra.direcao) {}

Maquina* Maquina::cria(char tipo, char direcao) {
    if (!direcaoValida(direcao)) return nullptr;

    // Os prototipos fornecem o estado inicial de cada tipo.
    static const Perfuradora perfuradora('d');
    static const Transportador transportador('d');
    static const Refinaria refinaria('d');
    static const Oficina oficina('d');
    static const Silo silo('d');
    static const Lancador lancador('d');
    static const std::map<char, const Maquina*> prototipos{
        {'p', &perfuradora}, {'t', &transportador}, {'r', &refinaria},
        {'o', &oficina}, {'s', &silo}, {'l', &lancador},
    };

    const std::map<char, const Maquina*>::const_iterator it = prototipos.find(tipo);
    if (it == prototipos.end()) return nullptr;
    Maquina* maquina = it->second->clone();
    maquina->roda(direcao);
    return maquina;
}

bool Maquina::direcaoValida(char direcao) {
    return procuraDirecao(direcao) != nullptr;
}

char Maquina::obtemDirecao() const { return direcao; }

void Maquina::deslocaParaSaida(int& linha, int& coluna) const {
    const Direcao* dados = procuraDirecao(direcao);
    if (dados == nullptr) return;
    linha += dados->deltaLinha;
    coluna += dados->deltaColuna;
}

char Maquina::obtemSetaDirecao() const {
    const Direcao* dados = procuraDirecao(direcao);
    return dados != nullptr ? dados->seta : '>';
}
int Maquina::obtemCusto() const { return custo; }
char Maquina::obtemSimbolo() const { return simbolo; }

void Maquina::roda(char novaDirecao) {
    if (direcaoValida(novaDirecao)) direcao = novaDirecao;
}

void Maquina::atualizaNumeroEngenheiros(int quantidade) {
    if (quantidade >= 0) numeroEngenheiros = quantidade;
}

void Maquina::descreve(std::ostream& saida, bool detalhe) const {
    saida << nome << " | direcao: " << direcao;
    if (detalhe) saida << " | custo de compra: " << custo;
    saida << " | ";
    descreveConteudo(saida, detalhe);
}

void Maquina::descreveConteudo(std::ostream& saida, bool) const {
    saida << "vazia";
}

void Maquina::preparaInstante(Terreno&, long long, std::mt19937&, std::string&) {}
ItemGuardado Maquina::obtemSaida(long long) const { return {}; }
bool Maquina::recebe(const ItemGuardado&, long long) { return false; }
void Maquina::removeSaida() {}

ItemGuardado Maquina::itemParaEntregar(long long instante) const {
    return obtemSaida(instante);
}

bool Maquina::tentaEntregar(Maquina& destino, long long instante) {
    const ItemGuardado item = obtemSaida(instante);
    if (this == &destino || !item.existe() || !destino.recebe(item, instante)) return false;
    removeSaida();
    return true;
}

int Maquina::obtemCustoMelhoria() const { return -1; }
void Maquina::melhora() {}

ItemGuardado Maquina::recolheEnvio() { return {}; }

int Maquina::duracaoEfetiva(int duracaoBase) const {
    const long long duracao = duracaoBase -
        1LL * numeroEngenheiros * Settings::engenheiro_reducao_duracao;
    return duracao < Settings::maquina_duracao_minima
        ? Settings::maquina_duracao_minima : int(duracao);
}

bool Maquina::perdeItem(int probabilidade, std::mt19937& gerador) const {
    std::uniform_int_distribution<int> sorteia(1, 100);
    return sorteia(gerador) <= probabilidade;
}
