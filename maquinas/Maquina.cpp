#include "Maquina.h"
#include "Silo.h"
#include "TiposMaquina.h"
#include "../settings/Settings.h"

#include <array>
#include <map>
#include <ostream>

namespace {
    struct Direcao {
        char codigo;
        Coordenada deslocamento;
        char seta;
    };

    const Direcao* procuraDirecao(char codigo) noexcept {
        static const std::array<Direcao, 4> direcoes{{
            {'c', Coordenada(-1, 0), '^'},
            {'b', Coordenada(1, 0), 'v'},
            {'e', Coordenada(0, -1), '<'},
            {'d', Coordenada(0, 1), '>'},
        }};
        for (const Direcao& direcao : direcoes) {
            if (direcao.codigo == codigo) return &direcao;
        }
        return nullptr;
    }

    const Maquina* procuraPrototipo(char tipo) {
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
        const auto it = prototipos.find(tipo);
        return it != prototipos.end() ? it->second : nullptr;
    }
}

Maquina::Maquina(const std::string& nomeMaquina, char simboloMaquina, int custoMaquina, char direcaoMaquina)
    : nome(nomeMaquina), simbolo(simboloMaquina), custo(custoMaquina), direcao(direcaoMaquina) {}

Maquina::Maquina(const Maquina& outra)
    : nome(outra.nome), simbolo(outra.simbolo),
      custo(outra.custo), direcao(outra.direcao) {}

Maquina* Maquina::cria(char tipo, char direcaoInicial) {
    if (!direcaoValida(direcaoInicial)) return nullptr;
    const Maquina* prototipo = procuraPrototipo(tipo);
    if (prototipo == nullptr) return nullptr;
    Maquina* maquina = prototipo->clone();
    maquina->roda(direcaoInicial);
    return maquina;
}

bool Maquina::tipoValido(char tipo) {
    return procuraPrototipo(tipo) != nullptr;
}

bool Maquina::direcaoValida(char codigoDirecao) noexcept {
    return procuraDirecao(codigoDirecao) != nullptr;
}

char Maquina::obtemDirecao() const noexcept { return direcao; }

Coordenada Maquina::deslocaParaSaida(Coordenada origem) const noexcept {
    const Direcao* dados = procuraDirecao(direcao);
    if (dados == nullptr) return origem;
    return origem + dados->deslocamento;
}

char Maquina::obtemSetaDirecao() const noexcept {
    const Direcao* dados = procuraDirecao(direcao);
    return dados != nullptr ? dados->seta : '>';
}
int Maquina::obtemCusto() const noexcept { return custo; }
char Maquina::obtemSimbolo() const noexcept { return simbolo; }

void Maquina::roda(char novaDirecao) noexcept {
    if (direcaoValida(novaDirecao)) direcao = novaDirecao;
}

void Maquina::atualizaNumeroEngenheiros(int quantidade) noexcept {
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
    if (this == &destino || !item || !destino.recebe(item, instante)) return false;
    removeSaida();
    return true;
}

int Maquina::obtemCustoMelhoria() const noexcept { return -1; }
void Maquina::melhora() {}

ItemGuardado Maquina::recolheEnvio() { return {}; }

int Maquina::duracaoEfetiva(int duracaoBase) const noexcept {
    const long long duracao = duracaoBase -
        1LL * numeroEngenheiros * Settings::engenheiro_reducao_duracao;
    return duracao < Settings::maquina_duracao_minima
        ? Settings::maquina_duracao_minima : int(duracao);
}

int Maquina::custoMelhoriaProbabilidade(int probabilidadeAtual, int reducao, int custo) noexcept {
    return probabilidadeAtual > 0 && reducao > 0 ? custo : -1;
}

void Maquina::aplicaMelhoriaProbabilidade(int& probabilidadeAtual, int reducao) noexcept {
    if (probabilidadeAtual <= 0 || reducao <= 0) return;
    probabilidadeAtual -= reducao;
    if (probabilidadeAtual < 0) probabilidadeAtual = 0;
}

bool Maquina::perdeItem(int probabilidade, std::mt19937& gerador) const {
    std::uniform_int_distribution<int> sorteia(1, 100);
    return sorteia(gerador) <= probabilidade;
}
