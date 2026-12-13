#include "TiposMaquina.h"
#include "../itens/TiposItem.h"
#include "../settings/Settings.h"
#include "../terreno/Terreno.h"

#include <cstddef>
#include <ostream>

Perfuradora::Perfuradora(char direcaoInicial)
    : Maquina("Perfuradora", 'P', Settings::perfuradora_custo, direcaoInicial),
      probabilidadePerda(Settings::perfuradora_prob_perda) {}

void Perfuradora::preparaInstante(Terreno& terreno, long long instante,
                                 std::mt19937& gerador, std::string& evento) {
    if (!terreno.temRecurso()) {
        progresso = 0;
        return;
    }
    const int periodo = duracaoEfetiva(Settings::perfuradora_periodo);
    if (progresso < periodo) ++progresso;
    if (Settings::perfuradora_capacidade < 1 ||
        int(pendentes.size()) >= Settings::perfuradora_capacidade) return;
    if (progresso < periodo) return;
    progresso = 0;
    const ItemGuardado item = terreno.extrai();
    if (!item) return;
    if (perdeItem(probabilidadePerda, gerador)) {
        evento = "Perdeu " + item->obtemNome() + " na extracao";
    } else {
        pendentes.push_back({item, instante});
        evento = "Extraiu " + item->obtemNome();
    }
}

ItemGuardado Perfuradora::obtemSaida(long long instante) const {
    if (pendentes.empty() || pendentes.front().instante >= instante) return {};
    return pendentes.front().item;
}

void Perfuradora::removeSaida() {
    if (pendentes.empty()) return;
    pendentes.erase(pendentes.begin());
}

void Perfuradora::descreveConteudo(std::ostream& saida, bool detalhe) const {
    if (pendentes.empty()) saida << "vazia";
    else {
        saida << pendentes.front().item;
        if (detalhe) {
            for (std::size_t i = 1; i < pendentes.size(); ++i)
                saida << " | " << pendentes[i].item;
        } else if (pendentes.size() > 1) {
            saida << " | total: " << pendentes.size();
        }
    }
    if (detalhe) {
        const int periodo = duracaoEfetiva(Settings::perfuradora_periodo);
        const int progressoVisivel = progresso > periodo ? periodo : progresso;
        saida << " | perda: " << probabilidadePerda << '%'
              << " | progresso: " << progressoVisivel << '/' << periodo;
    }
}

Transportador::Transportador(char direcaoInicial)
    : Maquina("Transportador", '>', Settings::transportador_custo, direcaoInicial) {}

char Transportador::obtemSimbolo() const noexcept {
    if (!conteudo.empty()) return conteudo.front().item->obtemSimbolo();
    return obtemSetaDirecao();
}

Refinaria::Refinaria(char direcaoInicial)
    : Maquina("Refinaria", 'R', Settings::refinaria_custo, direcaoInicial) {}

Oficina::Oficina(char direcaoInicial)
    : Maquina("Oficina", 'O', Settings::oficina_custo, direcaoInicial),
      receita{{{ItemGuardado(new PlacaFerro()), Settings::oficina_receita_placas_ferro, 0},
               {ItemGuardado(new SilicioPuro()), Settings::oficina_receita_silicio_puro, 0},
               {ItemGuardado(new Agua()), Settings::oficina_receita_agua, 0}}} {}

Lancador::Lancador(char direcaoInicial)
    : Maquina("Lancador", 'L', Settings::lancador_custo, direcaoInicial),
      probabilidadePerda(Settings::lancador_prob_perda) {}

bool Transportador::recebe(const ItemGuardado& item, long long instante) {
    if (!item || Settings::transportador_capacidade < 1 ||
        int(conteudo.size()) >= Settings::transportador_capacidade) return false;
    conteudo.push_back({item, instante});
    return true;
}

ItemGuardado Transportador::obtemSaida(long long instante) const {
    if (conteudo.empty() || conteudo.front().instante >= instante) return {};
    return conteudo.front().item;
}

void Transportador::removeSaida() {
    if (conteudo.empty()) return;
    conteudo.erase(conteudo.begin());
}

void Transportador::descreveConteudo(std::ostream& saida, bool detalhe) const {
    if (conteudo.empty()) {
        saida << "vazio";
        return;
    }
    saida << conteudo.front().item;
    if (detalhe) {
        for (std::size_t i = 1; i < conteudo.size(); ++i)
            saida << " | " << conteudo[i].item;
    } else if (conteudo.size() > 1) {
        saida << " | total: " << conteudo.size();
    }
}

bool Refinaria::recebe(const ItemGuardado& item, long long instante) {
    if (conteudo || !item || !item->materiaPrima()) return false;
    conteudo = item;
    instanteEntrada = instante;
    progresso = 0;
    pronta = false;
    return true;
}

void Refinaria::preparaInstante(Terreno&, long long instante,
                                std::mt19937&, std::string& evento) {
    if (!conteudo || pronta || instante <= instanteEntrada) return;
    ++progresso;
    if (progresso < duracaoEfetiva(Settings::refinaria_duracao)) return;
    conteudo = ItemGuardado(conteudo->transformaEm());
    pronta = true;
    instanteConclusao = instante;
    evento = "Produziu " + conteudo->obtemNome();
}

ItemGuardado Refinaria::obtemSaida(long long instante) const {
    return pronta && instanteConclusao < instante ? conteudo : ItemGuardado();
}

void Refinaria::removeSaida() {
    conteudo = ItemGuardado();
    pronta = false;
    progresso = 0;
}

void Refinaria::descreveConteudo(std::ostream& saida, bool detalhe) const {
    if (conteudo) saida << conteudo;
    else saida << "vazia";
    if (detalhe) {
        const int duracao = duracaoEfetiva(Settings::refinaria_duracao);
        const int progressoVisivel = progresso > duracao ? duracao : progresso;
        saida << " | progresso: " << progressoVisivel << "/" << duracao
              << (pronta ? " | produto pronto" : "");
    }
}

int Oficina::obtemDuracao() const noexcept {
    const int duracao = Settings::oficina_duracao -
                        melhorias * Settings::oficina_melhoria_reducao_duracao;
    return duracaoEfetiva(duracao);
}

bool Oficina::receitaCompleta() const noexcept {
    for (const Ingrediente& ingrediente : receita) {
        if (ingrediente.recebido < ingrediente.necessario) return false;
    }
    return true;
}

bool Oficina::recebe(const ItemGuardado& item, long long instante) {
    if (!item || emProducao || !produzidos.empty()) return false;
    for (Ingrediente& ingrediente : receita) {
        if (item != ingrediente.modelo) continue;
        if (ingrediente.recebido >= ingrediente.necessario) return false;
        ++ingrediente.recebido;
        if (receitaCompleta()) {
            emProducao = true;
            progresso = 0;
            instanteInicio = instante;
        }
        return true;
    }
    return false;
}

void Oficina::preparaInstante(Terreno&, long long instante,
                              std::mt19937&, std::string& evento) {
    if (!emProducao || instante <= instanteInicio) return;
    ++progresso;
    if (progresso < obtemDuracao()) return;
    for (Ingrediente& ingrediente : receita) ingrediente.recebido = 0;
    produzidos.clear();
    const int quantidadeProduzida = Settings::oficina_receita_kits_produzidos > 0
        ? Settings::oficina_receita_kits_produzidos : 0;
    produzidos.reserve(static_cast<std::size_t>(quantidadeProduzida));
    for (int i = 0; i < quantidadeProduzida; ++i) {
        produzidos.emplace_back(new KitHabitat());
    }
    emProducao = false;
    if (produzidos.empty()) progresso = 0;
    instanteConclusao = instante;
    evento = "Produziu " + std::to_string(produzidos.size()) + " kit(s) de habitat";
}

ItemGuardado Oficina::obtemSaida(long long instante) const {
    return !produzidos.empty() && instanteConclusao < instante
        ? produzidos.back() : ItemGuardado();
}

void Oficina::removeSaida() {
    if (produzidos.empty()) return;
    produzidos.pop_back();
    if (produzidos.empty()) progresso = 0;
}

int Oficina::obtemCustoMelhoria() const noexcept {
    return melhorias < Settings::oficina_melhoria_max
        ? Settings::oficina_melhoria_custo : -1;
}

void Oficina::melhora() {
    if (obtemCustoMelhoria() >= 0) ++melhorias;
}

void Oficina::descreveConteudo(std::ostream& saida, bool detalhe) const {
    saida << "kits prontos: " << produzidos.size();
    for (const Ingrediente& ingrediente : receita) {
        saida << " | " << ingrediente.modelo->obtemNome()
              << ": " << ingrediente.recebido;
        if (detalhe) saida << '/' << ingrediente.necessario;
    }
    if (detalhe) {
        const int duracao = obtemDuracao();
        const int progressoVisivel = progresso > duracao ? duracao : progresso;
        saida << " | melhorias: " << melhorias << '/' << Settings::oficina_melhoria_max
              << " | duracao: " << duracao
              << " | progresso: " << progressoVisivel << '/' << duracao;
        if (emProducao) saida << " | em producao";
        else if (!produzidos.empty()) saida << " | aguarda entrega";
        else saida << " | aguarda ingredientes";
    }
}

int Perfuradora::obtemCustoMelhoria() const noexcept {
    return custoMelhoriaProbabilidade(
        probabilidadePerda, Settings::perfuradora_melhoria_reducao_prob, Settings::perfuradora_melhoria_custo);
}

void Perfuradora::melhora() {
    aplicaMelhoriaProbabilidade(probabilidadePerda, Settings::perfuradora_melhoria_reducao_prob);
}

bool Lancador::recebe(const ItemGuardado& item, long long instante) {
    if (!item || conteudo) return false;
    conteudo = item;
    instanteEntrada = instante;
    return true;
}

void Lancador::preparaInstante(Terreno&, long long instante,
                              std::mt19937& gerador, std::string& evento) {
    const int duracao = duracaoEfetiva(Settings::lancador_recarga);
    if (recarga < duracao) ++recarga;
    if (recarga < duracao || !conteudo || instanteEntrada >= instante) return;
    recarga = 0;
    if (perdeItem(probabilidadePerda, gerador)) {
        evento = "Perdeu " + conteudo->obtemNome() + " no lancamento";
    } else {
        envio = conteudo;
        evento = "Enviou " + conteudo->obtemNome() + " (+" +
                 std::to_string(conteudo->obtemValor()) + " creditos)";
    }
    conteudo = ItemGuardado();
}

ItemGuardado Lancador::recolheEnvio() {
    const ItemGuardado resultado = envio;
    envio = ItemGuardado();
    return resultado;
}

int Lancador::obtemCustoMelhoria() const noexcept {
    return custoMelhoriaProbabilidade(
        probabilidadePerda, Settings::lancador_melhoria_reducao_prob, Settings::lancador_melhoria_custo);
}

void Lancador::melhora() {
    aplicaMelhoriaProbabilidade(probabilidadePerda, Settings::lancador_melhoria_reducao_prob);
}

void Lancador::descreveConteudo(std::ostream& saida, bool detalhe) const {
    saida << conteudo;
    if (detalhe) {
        const int duracao = duracaoEfetiva(Settings::lancador_recarga);
        const int recargaVisivel = recarga > duracao ? duracao : recarga;
        saida << " | perda: " << probabilidadePerda << '%'
              << " | recarga: " << recargaVisivel << '/' << duracao;
    }
}

Maquina* Perfuradora::clone() const { return new Perfuradora(*this); }

Maquina* Transportador::clone() const { return new Transportador(*this); }

Maquina* Refinaria::clone() const { return new Refinaria(*this); }

Maquina* Oficina::clone() const { return new Oficina(*this); }

Maquina* Lancador::clone() const { return new Lancador(*this); }
