#include "TiposMaquina.h"
#include "../settings/Settings.h"
#include "../terreno/terreno.h"

#include <ostream>

Perfuradora::Perfuradora(char direcao)
    : Maquina("Perfuradora", 'P', Settings::perfuradora_custo, direcao) {}

void Perfuradora::preparaInstante(Terreno& terreno, long long instante,
                                 std::mt19937& gerador, std::string& evento) {
    const int periodo = duracaoEfetiva(Settings::perfuradora_periodo);
    if (progresso < periodo) ++progresso;
    if (Settings::perfuradora_capacidade < 1 ||
        int(pendentes.size()) >= Settings::perfuradora_capacidade) return;
    if (progresso < periodo) return;
    progresso = 0;
    const ItemGuardado item = terreno.extrai();
    if (!item.existe()) return;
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

void Perfuradora::removeSaida() { pendentes.erase(pendentes.begin()); }

void Perfuradora::descreveConteudo(std::ostream& saida, bool detalhe) const {
    if (pendentes.empty()) saida << "vazia";
    else {
        saida << pendentes.front().item->descricao();
        if (detalhe) {
            for (std::size_t i = 1; i < pendentes.size(); ++i)
                saida << " | " << pendentes[i].item->descricao();
        } else if (pendentes.size() > 1) {
            saida << " | total: " << pendentes.size();
        }
    }
    if (detalhe) {
        saida << " | perda: " << probabilidadePerda << '%'
              << " | progresso: " << progresso << '/'
              << duracaoEfetiva(Settings::perfuradora_periodo);
    }
}

Transportador::Transportador(char direcao)
    : Maquina("Transportador", '>', Settings::transportador_custo, direcao) {}

char Transportador::obtemSimbolo() const {
    if (!conteudo.empty()) return conteudo.front().item->obtemSimbolo();
    switch (obtemDirecao()) {
        case 'c': return '^';
        case 'b': return 'v';
        case 'e': return '<';
        default: return '>';
    }
}

Refinaria::Refinaria(char direcao)
    : Maquina("Refinaria", 'R', Settings::refinaria_custo, direcao) {}

Oficina::Oficina(char direcao)
    : Maquina("Oficina", 'O', Settings::oficina_custo, direcao),
      receita{{Item::Tipo::Placa, Settings::oficina_receita_placas_ferro, 0},
              {Item::Tipo::SilicioPuro, Settings::oficina_receita_silicio_puro, 0},
              {Item::Tipo::Agua, Settings::oficina_receita_agua, 0}} {}

Lancador::Lancador(char direcao)
    : Maquina("Lancador", 'L', Settings::lancador_custo, direcao) {}

bool Transportador::recebe(const ItemGuardado& item, long long instante) {
    if (!item.existe() || Settings::transportador_capacidade < 1 ||
        int(conteudo.size()) >= Settings::transportador_capacidade) return false;
    conteudo.push_back({item, instante});
    return true;
}

ItemGuardado Transportador::obtemSaida(long long instante) const {
    if (conteudo.empty() || conteudo.front().instante >= instante) return {};
    return conteudo.front().item;
}

void Transportador::removeSaida() { conteudo.erase(conteudo.begin()); }

void Transportador::descreveConteudo(std::ostream& saida, bool detalhe) const {
    if (conteudo.empty()) {
        saida << "vazio";
        return;
    }
    saida << conteudo.front().item->descricao();
    if (detalhe) {
        for (std::size_t i = 1; i < conteudo.size(); ++i)
            saida << " | " << conteudo[i].item->descricao();
    } else if (conteudo.size() > 1) {
        saida << " | total: " << conteudo.size();
    }
}

bool Refinaria::recebe(const ItemGuardado& item, long long instante) {
    if (conteudo.existe() || !item.existe() || !item->materiaPrima()) return false;
    conteudo = item;
    instanteEntrada = instante;
    progresso = 0;
    pronta = false;
    return true;
}

void Refinaria::preparaInstante(Terreno&, long long instante,
                                std::mt19937&, std::string& evento) {
    if (!conteudo.existe() || pronta || instante <= instanteEntrada) return;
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
    saida << (conteudo.existe() ? conteudo->descricao() : "vazia");
    if (detalhe) saida << " | progresso: " << progresso << "/"
                       << duracaoEfetiva(Settings::refinaria_duracao)
                       << (pronta ? " | produto pronto" : "");
}

int Oficina::obtemDuracao() const {
    const int duracao = Settings::oficina_duracao -
                        melhorias * Settings::oficina_melhoria_reducao_duracao;
    return duracaoEfetiva(duracao);
}

bool Oficina::receitaCompleta() const {
    for (const Ingrediente& ingrediente : receita) {
        if (ingrediente.recebido < ingrediente.necessario) return false;
    }
    return true;
}

bool Oficina::recebe(const ItemGuardado& item, long long instante) {
    if (!item.existe() || emProducao || kitsProntos > 0) return false;
    for (Ingrediente& ingrediente : receita) {
        if (item->obtemTipo() != ingrediente.tipo) continue;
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
    kitsProntos = Settings::oficina_receita_kits_produzidos;
    emProducao = false;
    instanteConclusao = instante;
    evento = "Produziu " + std::to_string(kitsProntos) + " kit(s) de habitat";
}

ItemGuardado Oficina::obtemSaida(long long instante) const {
    return kitsProntos > 0 && instanteConclusao < instante
        ? ItemGuardado(Item::Tipo::Kit) : ItemGuardado();
}

void Oficina::removeSaida() {
    --kitsProntos;
    if (kitsProntos == 0) progresso = 0;
}

int Oficina::obtemCustoMelhoria() const {
    return melhorias < Settings::oficina_melhoria_max
        ? Settings::oficina_melhoria_custo : -1;
}

void Oficina::melhora() {
    if (obtemCustoMelhoria() >= 0) ++melhorias;
}

void Oficina::descreveConteudo(std::ostream& saida, bool detalhe) const {
    saida << "kits prontos: " << kitsProntos;
    for (const Ingrediente& ingrediente : receita) {
        saida << " | " << ItemGuardado(ingrediente.tipo)->obtemNome()
              << ": " << ingrediente.recebido;
        if (detalhe) saida << '/' << ingrediente.necessario;
    }
    if (detalhe) {
        saida << " | melhorias: " << melhorias << '/' << Settings::oficina_melhoria_max
              << " | duracao: " << obtemDuracao()
              << " | progresso: " << progresso << '/' << obtemDuracao();
        if (emProducao) saida << " | em producao";
        else if (kitsProntos > 0) saida << " | aguarda entrega";
        else saida << " | aguarda ingredientes";
    }
}

int Perfuradora::obtemCustoMelhoria() const {
    return probabilidadePerda > 0 && Settings::perfuradora_melhoria_reducao_prob > 0
        ? Settings::perfuradora_melhoria_custo : -1;
}

void Perfuradora::melhora() {
    if (obtemCustoMelhoria() < 0) return;
    probabilidadePerda -= Settings::perfuradora_melhoria_reducao_prob;
    if (probabilidadePerda < 0) probabilidadePerda = 0;
}

bool Lancador::recebe(const ItemGuardado& item, long long instante) {
    if (!item.existe() || conteudo.existe()) return false;
    conteudo = item;
    instanteEntrada = instante;
    return true;
}

void Lancador::preparaInstante(Terreno&, long long instante,
                              std::mt19937& gerador, std::string& evento) {
    const int duracao = duracaoEfetiva(Settings::lancador_recarga);
    if (recarga < duracao) ++recarga;
    if (recarga < duracao || !conteudo.existe() || instanteEntrada >= instante) return;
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

int Lancador::obtemCustoMelhoria() const {
    return probabilidadePerda > 0 && Settings::lancador_melhoria_reducao_prob > 0
        ? Settings::lancador_melhoria_custo : -1;
}

void Lancador::melhora() {
    if (obtemCustoMelhoria() < 0) return;
    probabilidadePerda -= Settings::lancador_melhoria_reducao_prob;
    if (probabilidadePerda < 0) probabilidadePerda = 0;
}

void Lancador::descreveConteudo(std::ostream& saida, bool detalhe) const {
    saida << (conteudo.existe() ? conteudo->descricao() : "vazio");
    if (detalhe) {
        saida << " | perda: " << probabilidadePerda << '%'
              << " | recarga: " << recarga << '/'
              << duracaoEfetiva(Settings::lancador_recarga);
    }
}

Maquina* Perfuradora::clone() const { return new Perfuradora(*this); }

Maquina* Transportador::clone() const { return new Transportador(*this); }

Maquina* Refinaria::clone() const { return new Refinaria(*this); }

Maquina* Oficina::clone() const { return new Oficina(*this); }

Maquina* Lancador::clone() const { return new Lancador(*this); }
