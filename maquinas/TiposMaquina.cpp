#include "TiposMaquina.h"
#include "../settings/Settings.h"
#include "../terreno/terreno.h"

#include <ostream>

Perfuradora::Perfuradora(char direcao)
    : Maquina("Perfuradora", 'P', Settings::perfuradora_custo, direcao) {}

void Perfuradora::preparaInstante(Terreno& terreno, long long instante,
                                 std::mt19937& gerador, std::string& evento) {
    if (pendente.existe() || Settings::perfuradora_capacidade < 1) return;
    if (++progresso < duracaoEfetiva(Settings::perfuradora_periodo)) return;
    progresso = 0;
    pendente = terreno.extrai();
    if (!pendente.existe()) return;
    instanteExtracao = instante;
    if (perdeItem(probabilidadePerda, gerador)) {
        evento = "Perdeu " + pendente.obtemNome() + " na extracao";
        pendente = Item();
    } else {
        evento = "Extraiu " + pendente.obtemNome();
    }
}

Item Perfuradora::obtemSaida(long long instante) const {
    return instanteExtracao < instante ? pendente : Item();
}

void Perfuradora::removeSaida() { pendente = Item(); }

void Perfuradora::descreveConteudo(std::ostream& saida, bool detalhe) const {
    saida << (pendente.existe() ? pendente.descricao() : "vazia");
    if (detalhe) {
        saida << " | perda: " << probabilidadePerda << '%'
              << " | progresso: " << progresso << '/'
              << duracaoEfetiva(Settings::perfuradora_periodo);
    }
}

Transportador::Transportador(char direcao)
    : Maquina("Transportador", '>', Settings::transportador_custo, direcao) {}

char Transportador::obtemSimbolo() const {
    if (conteudo.existe()) return conteudo.obtemSimbolo();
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

bool Transportador::recebe(Item item, long long instante) {
    if (!item.existe() || conteudo.existe() || Settings::transportador_capacidade < 1)
        return false;
    conteudo = item;
    instanteEntrada = instante;
    return true;
}

Item Transportador::obtemSaida(long long instante) const {
    return instanteEntrada < instante ? conteudo : Item();
}

void Transportador::removeSaida() { conteudo = Item(); }

void Transportador::descreveConteudo(std::ostream& saida, bool) const {
    saida << (conteudo.existe() ? conteudo.descricao() : "vazio");
}

bool Refinaria::recebe(Item item, long long instante) {
    if (conteudo.existe() || !item.materiaPrima()) return false;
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
    conteudo = conteudo.refina();
    pronta = true;
    instanteConclusao = instante;
    evento = "Produziu " + conteudo.obtemNome();
}

Item Refinaria::obtemSaida(long long instante) const {
    return pronta && instanteConclusao < instante ? conteudo : Item();
}

void Refinaria::removeSaida() {
    conteudo = Item();
    pronta = false;
    progresso = 0;
}

void Refinaria::descreveConteudo(std::ostream& saida, bool detalhe) const {
    saida << (conteudo.existe() ? conteudo.descricao() : "vazia");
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

bool Oficina::recebe(Item item, long long instante) {
    if (emProducao || kitsProntos > 0) return false;
    for (Ingrediente& ingrediente : receita) {
        if (item.obtemTipo() != ingrediente.tipo) continue;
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

Item Oficina::obtemSaida(long long instante) const {
    return kitsProntos > 0 && instanteConclusao < instante
        ? Item(Item::Tipo::Kit) : Item();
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
        saida << " | " << Item(ingrediente.tipo).obtemNome()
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

bool Lancador::recebe(Item item, long long instante) {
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
        evento = "Perdeu " + conteudo.obtemNome() + " no lancamento";
    } else {
        envio = conteudo;
        evento = "Enviou " + conteudo.obtemNome() + " (+" +
                 std::to_string(conteudo.obtemValor()) + " creditos)";
    }
    conteudo = Item();
}

Item Lancador::recolheEnvio() {
    const Item resultado = envio;
    envio = Item();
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
    saida << (conteudo.existe() ? conteudo.descricao() : "vazio");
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
