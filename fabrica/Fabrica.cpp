#include "Fabrica.h"

#include "../maquinas/Maquina.h"
#include "../settings/Settings.h"
#include "../terreno/Terreno.h"

#include <fstream>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace {
    std::mt19937 &obtemGerador() {
        static std::random_device dispositivo;
        static std::mt19937 gerador(dispositivo());
        return gerador;
    }

    void validaIntervaloDepositos() {
        if (Settings::deposito_quantidade_min < 0 ||
            Settings::deposito_quantidade_min > Settings::deposito_quantidade_max) {
            throw std::invalid_argument("Intervalo de quantidades invalido em Settings.");
        }
    }

    void removeRetornoCarro(std::string &linha) {
        if (!linha.empty() && linha.back() == '\r') {
            linha.pop_back();
        }
    }

    void baralhaIndices(std::vector<std::size_t>& indices, std::mt19937& gerador) {
        for (std::size_t i = indices.size(); i > 1; --i) {
            std::uniform_int_distribution<std::size_t> sorteia(0, i - 1);
            std::swap(indices[i - 1], indices[sorteia(gerador)]);
        }
    }

    void colocaTerrenos(std::vector<char>& mapa, const std::vector<std::size_t>& indices,
                        std::size_t& proximo, char tipo, int quantidade) {
        for (int i = 0; i < quantidade; ++i) {
            mapa[indices[proximo++]] = tipo;
        }
    }
}

Fabrica::Fabrica(int nLinhas, int nColunas)
    : linhas(nLinhas),
      colunas(nColunas),
      creditos(Settings::fabrica_creditos_iniciais) {
    validaDimensoes();
    validaIntervaloDepositos();

    int numCrateras = Settings::fabrica_num_crateras;
    int numFerro = Settings::fabrica_num_depositos_ferro;
    int numSilicio = Settings::fabrica_num_depositos_silicio;
    int numGelo = Settings::fabrica_num_depositos_gelo;
    const int capacidade = linhas * colunas;
    // Validar antes da soma: cada quantidade fica limitada pela grelha.
    if (numCrateras < 0 || numFerro < 0 || numSilicio < 0 || numGelo < 0 ||
        numCrateras > capacidade || numFerro > capacidade ||
        numSilicio > capacidade || numGelo > capacidade) {
        throw std::invalid_argument("A fabrica nao tem posicoes suficientes para os terrenos definidos em Settings.");
    }
    const int totalEspeciais = numCrateras + numFerro + numSilicio + numGelo;
    if (totalEspeciais > capacidade) {
        throw std::invalid_argument("A fabrica nao tem posicoes suficientes para os terrenos definidos em Settings.");
    }

    std::vector<char> mapa(static_cast<std::size_t>(capacidade), '.');
    std::vector<std::size_t> indices(static_cast<std::size_t>(capacidade));
    for (std::size_t i = 0; i < indices.size(); ++i) {
        indices[i] = i;
    }
    baralhaIndices(indices, obtemGerador());

    std::size_t proximo = 0;
    colocaTerrenos(mapa, indices, proximo, '#', numCrateras);
    colocaTerrenos(mapa, indices, proximo, '%', numFerro);
    colocaTerrenos(mapa, indices, proximo, '$', numSilicio);
    colocaTerrenos(mapa, indices, proximo, '~', numGelo);

    criaTerrenos(mapa);
}


Fabrica::Fabrica(const std::string &caminhoMapa)
    : linhas(0), colunas(0),
      creditos(Settings::fabrica_creditos_iniciais) {
    validaIntervaloDepositos();

    std::ifstream ficheiro(caminhoMapa);
    if (!ficheiro) {
        throw std::runtime_error("Nao foi possivel abrir o ficheiro de mapa.");
    }

    std::string cabecalho;
    if (!std::getline(ficheiro, cabecalho)) {
        throw std::runtime_error("Falta a primeira linha do mapa.");
    }
    removeRetornoCarro(cabecalho);

    std::istringstream entradaCabecalho(cabecalho);
    std::string textoLinhas, textoColunas;
    std::string textoExtra;
    entradaCabecalho >> textoLinhas >> textoColunas;
    std::istringstream entradaLinhas(textoLinhas), entradaColunas(textoColunas);
    char resto;
    if (!(entradaLinhas >> linhas) || (entradaLinhas >> resto) ||
        !(entradaColunas >> colunas) || (entradaColunas >> resto) ||
        (entradaCabecalho >> textoExtra)) {
        throw std::invalid_argument("A primeira linha do mapa deve conter apenas duas dimensoes inteiras.");
    }
    validaDimensoes();

    std::vector<char> mapa(
        static_cast<std::size_t>(linhas) * static_cast<std::size_t>(colunas), '.');
    for (int linha = 0; linha < linhas; ++linha) {
        std::string texto;
        if (!std::getline(ficheiro, texto)) {
            throw std::runtime_error("Faltam linhas no mapa.");
        }
        removeRetornoCarro(texto);
        const std::string::size_type comprimentoEsperado = static_cast<std::string::size_type>(colunas);
        if (texto.size() != comprimentoEsperado) {
            throw std::invalid_argument("Uma linha do mapa nao tem o numero esperado de colunas.");
        }
        for (int coluna = 0; coluna < colunas; ++coluna) {
            const char caracter = texto[static_cast<std::string::size_type>(coluna)];
            if (caracter != '.' && caracter != '#' && caracter != '%' &&
                caracter != '$' && caracter != '~') {
                throw std::invalid_argument("O mapa contem um caracter de terreno invalido.");
            }
            mapa[indice(Coordenada(linha, coluna))] = caracter;
        }
    }

    std::string linhaExtra;
    if (std::getline(ficheiro, linhaExtra)) {
        throw std::invalid_argument("O mapa contem linhas a mais.");
    }
    if (ficheiro.bad()) {
        throw std::runtime_error("Erro durante a leitura do mapa.");
    }
    criaTerrenos(mapa);
}

void Fabrica::validaDimensoes() const {
    if (linhas < 1 || linhas > Settings::fabrica_max_linhas ||
        colunas < 1 || colunas > Settings::fabrica_max_colunas) {
        throw std::invalid_argument("Dimensoes da fabrica invalidas.");
    }
}

void Fabrica::criaTerrenos(const std::vector<char>& mapa) {
    std::uniform_int_distribution<int> sorteiaQuantidade(
        Settings::deposito_quantidade_min,
        Settings::deposito_quantidade_max
    );

    posicoes.clear();
    posicoes.reserve(mapa.size());
    for (const char tipo : mapa) {
        const bool deposito = tipo == '%' || tipo == '$' || tipo == '~';
        const int quantidade = deposito ? sorteiaQuantidade(obtemGerador()) : 0;
        posicoes.emplace_back(tipo, quantidade);
    }
}

Fabrica::Fabrica(const Fabrica& outra)
    : linhas(outra.linhas), colunas(outra.colunas), creditos(outra.creditos),
      instante(outra.instante), numeroMaquinas(outra.numeroMaquinas),
      eventos(outra.eventos), resumo(outra.resumo),
      engenheiros(outra.engenheiros), envios(outra.envios),
      posicoes(outra.posicoes) {
    // A copia conserva os engenheiros, mas nunca as suas associacoes.
    for (auto& [id, engenheiro] : engenheiros) {
        (void)id;
        engenheiro.liberta();
    }
}

Fabrica::Fabrica(Fabrica&& outra) noexcept
    : linhas(outra.linhas), colunas(outra.colunas), creditos(outra.creditos),
      instante(outra.instante), numeroMaquinas(outra.numeroMaquinas),
      eventos(std::move(outra.eventos)), resumo(outra.resumo),
      engenheiros(std::move(outra.engenheiros)), envios(outra.envios),
      posicoes(std::move(outra.posicoes)) {
    outra.linhas = 0;
    outra.colunas = 0;
    outra.numeroMaquinas = 0;
}

Fabrica& Fabrica::operator=(Fabrica outra) noexcept {
    std::swap(linhas, outra.linhas);
    std::swap(colunas, outra.colunas);
    std::swap(creditos, outra.creditos);
    std::swap(instante, outra.instante);
    std::swap(numeroMaquinas, outra.numeroMaquinas);
    std::swap(eventos, outra.eventos);
    std::swap(resumo, outra.resumo);
    std::swap(engenheiros, outra.engenheiros);
    std::swap(envios, outra.envios);
    std::swap(posicoes, outra.posicoes);
    return *this;
}

int Fabrica::obtemLinhas() const noexcept {
    return linhas;
}

int Fabrica::obtemColunas() const noexcept {
    return colunas;
}

int Fabrica::obtemCreditos() const noexcept {
    return creditos;
}

long long Fabrica::obtemInstante() const noexcept { return instante; }
int Fabrica::obtemNumeroMaquinas() const noexcept { return numeroMaquinas; }
long long Fabrica::obtemEnvios(Item::Tipo tipo) const noexcept {
    return tipo > Item::Tipo::Vazio && tipo < Item::Tipo::Total
        ? envios[static_cast<std::size_t>(tipo)] : 0;
}
std::span<const std::string> Fabrica::obtemEventos() const noexcept { return eventos; }
const Fabrica::ResumoInstante& Fabrica::obtemResumo() const noexcept { return resumo; }

bool Fabrica::contem(Coordenada pos) const noexcept {
    return pos.obtemLinha() >= 0 && pos.obtemLinha() < linhas &&
           pos.obtemColuna() >= 0 && pos.obtemColuna() < colunas;
}

std::size_t Fabrica::indice(Coordenada pos) const noexcept {
    return static_cast<std::size_t>(pos.obtemLinha()) * static_cast<std::size_t>(colunas) +
           static_cast<std::size_t>(pos.obtemColuna());
}

Posicao &Fabrica::obtemPosicao(Coordenada pos) {
    if (!contem(pos)) {
        throw std::out_of_range("Posicao fora dos limites da fabrica.");
    }
    return posicoes[indice(pos)];
}

const Posicao &Fabrica::obtemPosicao(Coordenada pos) const {
    if (!contem(pos)) {
        throw std::out_of_range("Posicao fora dos limites da fabrica.");
    }
    return posicoes[indice(pos)];
}

const Posicao& Fabrica::operator[](Coordenada pos) const {
    return obtemPosicao(pos);
}

std::string Fabrica::compra(char tipo, Coordenada pos, char direcao) {
    if (!contem(pos)) {
        return "Posicao fora da fabrica.";
    }
    Posicao& posicao = obtemPosicao(pos);
    if (posicao.obtemMaquina() != nullptr) {
        return "A posicao ja tem uma maquina.";
    }
    if (!posicao.obtemTerreno().permiteMaquina()) {
        return "Nao se pode comprar numa cratera.";
    }
    Maquina* maquina = Maquina::cria(tipo, direcao);
    if (maquina == nullptr) {
        return "Tipo de maquina ou direcao invalida.";
    }
    if (creditos < maquina->obtemCusto()) {
        delete maquina;
        return "Creditos insuficientes.";
    }
    if (!posicao.instalaMaquina(maquina)) {
        delete maquina;
        return "Nao foi possivel instalar a maquina.";
    }
    creditos -= maquina->obtemCusto();
    ++numeroMaquinas;
    verificaSaldo();
    return "";
}

std::string Fabrica::vende(Coordenada pos) {
    if (!contem(pos)) {
        return "Posicao fora da fabrica.";
    }
    Posicao& posicao = obtemPosicao(pos);
    const Maquina* maquina = posicao.obtemMaquina();
    if (maquina == nullptr) {
        return "A posicao nao tem maquina.";
    }
    const long long custo = maquina->obtemCusto();
    // O saldo usa creditos inteiros: a divisao descarta a parte fracionaria da venda.
    creditos += int(custo * Settings::maquina_percentagem_venda / 100);
    for (auto& [id, engenheiro] : engenheiros) {
        (void)id;
        if (engenheiro.estaAssociado() && engenheiro.obtemPosicaoMaquina() == pos) {
            engenheiro.liberta();
        }
    }
    posicao.removeMaquina();
    --numeroMaquinas;
    return "";
}

std::string Fabrica::roda(Coordenada pos, char direcao) {
    if (!contem(pos)) {
        return "Posicao fora da fabrica.";
    }
    if (!Maquina::direcaoValida(direcao)) {
        return "Direcao invalida.";
    }
    Maquina* maquina = obtemPosicao(pos).obtemMaquina();
    if (maquina == nullptr) {
        return "A posicao nao tem maquina.";
    }
    maquina->roda(direcao);
    return "";
}

void Fabrica::registaEvento(Coordenada pos, const std::string& descricao) {
    eventos.push_back(pos.comoTexto() + ": " + descricao);
}

void Fabrica::avanca() {
    ++instante;
    eventos.clear();
    resumo = ResumoInstante();

    // Todas as maquinas fazem primeiro o trabalho local.
    for (int linha = 0; linha < linhas; ++linha) {
        for (int coluna = 0; coluna < colunas; ++coluna) {
            const Coordenada coord(linha, coluna);
            Posicao& posicao = obtemPosicao(coord);
            Maquina* maquina = posicao.obtemMaquina();
            if (maquina == nullptr) {
                if (posicao.transformaDepositoEsgotado()) {
                    ++resumo.depositosEsgotados;
                    registaEvento(coord, "Deposito esgotado");
                }
                continue;
            }
            std::string evento;
            posicao.preparaInstante(instante, obtemGerador(), evento);
            if (!evento.empty()) {
                ++resumo.operacoes;
                registaEvento(coord, evento);
            }
            const ItemGuardado enviado = maquina->recolheEnvio();
            if (enviado) {
                creditos += enviado->obtemValor();
                ++resumo.envios;
                resumo.creditosEnvios += enviado->obtemValor();
                ++envios[static_cast<std::size_t>(enviado->obtemTipo())];
            }
            if (posicao.transformaDepositoEsgotado()) {
                ++resumo.depositosEsgotados;
                registaEvento(coord, "Deposito esgotado");
            }
        }
    }

    // So saem itens que ja estavam na origem antes deste instante.
    // Repete passagens para garantir simetria independentemente da direcao (d/e/c/b),
    // com no maximo uma entrega por maquina neste instante.
    std::vector<char> entregou(posicoes.size(), 0);
    bool houveEntrega = true;
    while (houveEntrega) {
        houveEntrega = false;
        for (int linha = 0; linha < linhas; ++linha) {
            for (int coluna = 0; coluna < colunas; ++coluna) {
                const Coordenada coord(linha, coluna);
                const std::size_t idx = indice(coord);
                if (entregou[idx] != 0) continue;
                Maquina* origem = obtemPosicao(coord).obtemMaquina();
                if (origem == nullptr) continue;
                const ItemGuardado item = origem->itemParaEntregar(instante);
                if (!item) continue;

                const Coordenada vizinha = origem->deslocaParaSaida(coord);
                Maquina* destino = contem(vizinha)
                    ? obtemPosicao(vizinha).obtemMaquina() : nullptr;
                if (destino != nullptr && origem->tentaEntregar(*destino, instante)) {
                    entregou[idx] = 1;
                    houveEntrega = true;
                    ++resumo.entregas;
                    registaEvento(coord, "Entregou " + item->obtemNome() + " a " + vizinha.comoTexto());
                }
            }
        }
    }
    for (int linha = 0; linha < linhas; ++linha) {
        for (int coluna = 0; coluna < colunas; ++coluna) {
            const Coordenada coord(linha, coluna);
            if (entregou[indice(coord)] != 0) continue;
            const Maquina* origem = obtemPosicao(coord).obtemMaquina();
            if (origem == nullptr) continue;
            const ItemGuardado item = origem->itemParaEntregar(instante);
            if (!item) continue;
            ++resumo.bloqueios;
            registaEvento(coord, "Bloqueada com " + item->obtemNome());
        }
    }
    const int salarios = int(engenheiros.size()) * Settings::engenheiro_salario;
    if (salarios != 0) {
        creditos -= salarios;
        eventos.push_back("Salarios: -" + std::to_string(salarios) + " creditos");
    }
    verificaSaldo();
}

std::string Fabrica::melhora(Coordenada pos) {
    if (!contem(pos)) return "Posicao fora da fabrica.";
    Maquina* maquina = obtemPosicao(pos).obtemMaquina();
    if (maquina == nullptr) return "A posicao nao tem maquina.";
    const int custo = maquina->obtemCustoMelhoria();
    if (custo < 0) return "A maquina nao tem melhoria disponivel.";
    if (creditos < custo) return "Creditos insuficientes.";
    maquina->melhora();
    creditos -= custo;
    verificaSaldo();
    return "";
}

const std::map<int, Engenheiro>& Fabrica::obtemEngenheiros() const noexcept {
    return engenheiros;
}

void Fabrica::atualizaEngenheirosEm(Coordenada pos) {
    if (!contem(pos)) return;
    Maquina* maquina = obtemPosicao(pos).obtemMaquina();
    if (maquina == nullptr) return;
    int quantidade = 0;
    for (const auto& [id, engenheiro] : engenheiros) {
        (void)id;
        if (engenheiro.estaAssociado() && engenheiro.obtemPosicaoMaquina() == pos) {
            ++quantidade;
        }
    }
    maquina->atualizaNumeroEngenheiros(quantidade);
}

void Fabrica::limpaEngenheirosNasMaquinas() noexcept {
    for (Posicao& posicao : posicoes) {
        Maquina* maquina = posicao.obtemMaquina();
        if (maquina != nullptr) maquina->atualizaNumeroEngenheiros(0);
    }
}

void Fabrica::verificaSaldo() {
    if (creditos > 0 || engenheiros.empty()) return;
    engenheiros.clear();
    limpaEngenheirosNasMaquinas();
    eventos.insert(eventos.begin(), "Todos os engenheiros abandonaram a fabrica");
}

std::string Fabrica::contrata(const std::string& nome) {
    if (nome.empty()) return "Nome de engenheiro invalido.";
    if (creditos < Settings::engenheiro_custo_contratacao)
        return "Creditos insuficientes.";
    Engenheiro novo(nome);
    const int novoId = novo.obtemId();
    engenheiros.emplace(novoId, std::move(novo));
    creditos -= Settings::engenheiro_custo_contratacao;
    verificaSaldo();
    return "";
}

std::string Fabrica::atribui(int id, Coordenada pos) {
    if (!contem(pos)) return "Posicao fora da fabrica.";
    if (obtemPosicao(pos).obtemMaquina() == nullptr) return "A posicao nao tem maquina.";
    const auto it = engenheiros.find(id);
    if (it == engenheiros.end()) return "Engenheiro inexistente.";
    const bool tinhaAnterior = it->second.estaAssociado();
    const Coordenada anterior = it->second.obtemPosicaoMaquina();
    it->second.atribui(pos);
    if (tinhaAnterior && anterior != pos) atualizaEngenheirosEm(anterior);
    atualizaEngenheirosEm(pos);
    return "";
}

std::string Fabrica::despede(int id) {
    const auto it = engenheiros.find(id);
    if (it == engenheiros.end()) return "Engenheiro inexistente.";
    const bool tinhaMaquina = it->second.estaAssociado();
    const Coordenada posAnterior = it->second.obtemPosicaoMaquina();
    engenheiros.erase(it);
    if (tinhaMaquina) atualizaEngenheirosEm(posAnterior);
    return "";
}
