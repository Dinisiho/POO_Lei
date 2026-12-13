#include "Interpretador.h"

#include "Comando.h"
#include "ComandosFabrica.h"
#include "ComandosGerais.h"
#include "ComandosGestao.h"
#include "ComandosSimulacao.h"
#include "../ecra/Ecra.h"
#include "../fabrica/Fabrica.h"
#include "../settings/Settings.h"
#include "../vista/VistaFabrica.h"

#include <exception>
#include <ostream>
#include <sstream>
#include <utility>

namespace {
    bool eLetra(char c) noexcept {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
    }

    std::string normalizaCaminho(const std::string& caminho) {
        std::string normalizado = caminho;
        for (char& c : normalizado) {
            if (c == '\\') c = '/';
        }

        std::string prefixo;
        std::size_t inicio = 0;
        bool absoluto = false;
        if (normalizado.size() >= 2 && eLetra(normalizado[0]) && normalizado[1] == ':') {
            char unidade = normalizado[0];
            if (unidade >= 'A' && unidade <= 'Z') {
                unidade = static_cast<char>(unidade - 'A' + 'a');
            }
            prefixo.push_back(unidade);
            prefixo.push_back(':');
            inicio = 2;
            if (inicio < normalizado.size() && normalizado[inicio] == '/') {
                prefixo.push_back('/');
                absoluto = true;
                ++inicio;
            }
        } else if (!normalizado.empty() && normalizado[0] == '/') {
            prefixo = "/";
            absoluto = true;
            inicio = 1;
        }

        std::vector<std::string> partes;
        std::size_t pos = inicio;
        while (pos <= normalizado.size()) {
            const std::size_t barra = normalizado.find('/', pos);
            const std::size_t fim = barra == std::string::npos ? normalizado.size() : barra;
            const std::string segmento = normalizado.substr(pos, fim - pos);
            if (!segmento.empty() && segmento != ".") {
                if (segmento == "..") {
                    if (!partes.empty() && partes.back() != "..") {
                        partes.pop_back();
                    } else if (!absoluto) {
                        partes.push_back("..");
                    }
                } else {
                    partes.push_back(segmento);
                }
            }
            if (barra == std::string::npos) break;
            pos = barra + 1;
        }

        std::string resultado = prefixo;
        for (std::size_t i = 0; i < partes.size(); ++i) {
            if (i > 0) resultado.push_back('/');
            resultado += partes[i];
        }
        return resultado.empty() ? "." : resultado;
    }
}

Interpretador::Interpretador() : fabrica(nullptr), terminar(false) {
    // O interpretador e proprietario das instancias dos comandos.
    comandos.reserve(17);
    try {
        comandos.push_back(new ComandoFabrica());
        comandos.push_back(new ComandoCarrega());
        comandos.push_back(new ComandoAvanca());
        comandos.push_back(new ComandoCompra());
        comandos.push_back(new ComandoVende());
        comandos.push_back(new ComandoRoda());
        comandos.push_back(new ComandoMelhora());
        comandos.push_back(new ComandoContrata());
        comandos.push_back(new ComandoAtribui());
        comandos.push_back(new ComandoDespede());
        comandos.push_back(new ComandoEstado());
        comandos.push_back(new ComandoLPosicao());
        comandos.push_back(new ComandoGrava());
        comandos.push_back(new ComandoRecupera());
        comandos.push_back(new ComandoExecuta());
        comandos.push_back(new ComandoAjuda());
        comandos.push_back(new ComandoFim());
    } catch (...) {
        for (Comando* comando : comandos) {
            delete comando;
        }
        throw;
    }
}

Interpretador::~Interpretador() {
    for (Comando* comando : comandos) {
        delete comando;
    }
    delete fabrica;
}

const Comando* Interpretador::procuraComando(const std::string& nome) const {
    for (const Comando* comando : comandos) {
        if (comando->nome() == nome) {
            return comando;
        }
    }
    return nullptr;
}

void Interpretador::processaLinha(const std::string& linha, std::ostream& saida) {
    if (terminar) return;

    std::istringstream entrada(linha);
    std::string palavra;
    if (!(entrada >> palavra)) return;

    const Comando* comando = procuraComando(palavra);
    if (comando == nullptr) {
        saida << "Comando desconhecido: " << palavra << ". Usa 'ajuda'.\n";
        return;
    }

    std::string argumentos;
    std::getline(entrada, argumentos);
    if (!comando->valida(argumentos, saida)) return;
    if (comando->exigeFabrica() && fabrica == nullptr) {
        saida << "Erro: cria primeiro uma fabrica (fabrica ou carrega).\n";
        return;
    }
    comando->executa(*this, argumentos, saida);
}

void Interpretador::executaFicheiro(const std::string& caminho, std::ostream& saida) {
    FicheiroComandos novo{caminho, normalizaCaminho(caminho), std::ifstream(caminho)};
    if (!novo.entrada) {
        saida << "Erro: nao foi possivel abrir o ficheiro '" << caminho << "'.\n";
        return;
    }

    for (const FicheiroComandos& ativo : ficheirosEmExecucao) {
        if (ativo.caminhoNormalizado == novo.caminhoNormalizado) {
            saida << "Erro: execucao recursiva do mesmo ficheiro: " << caminho << "\n";
            return;
        }
    }

    const bool iniciaLeitura = ficheirosEmExecucao.empty();
    ficheirosEmExecucao.push_back(std::move(novo));
    if (!iniciaLeitura) return;

    std::string linha;
    while (!terminar && !ficheirosEmExecucao.empty()) {
        FicheiroComandos& ativo = ficheirosEmExecucao.back();
        if (std::getline(ativo.entrada, linha)) {
            if (!linha.empty() && linha.back() == '\r') linha.pop_back();
            ++ativo.numeroLinha;
            saida << "[" << ativo.caminho << ":" << ativo.numeroLinha << "] " << linha << '\n';
            processaLinha(linha, saida);
        } else {
            if (ativo.entrada.bad()) {
                saida << "Erro: falha de leitura no ficheiro '" << ativo.caminho << "'.\n";
            }
            ficheirosEmExecucao.pop_back();
        }
    }
    ficheirosEmExecucao.clear();
}

void Interpretador::mostraAjuda(const std::string& nomeComando, std::ostream& saida) const {
    if (nomeComando.empty()) {
        saida << "Comandos disponiveis:\n";
        for (const Comando* comando : comandos) {
            saida << "  " << comando->sintaxe() << '\n';
        }
        return;
    }

    const Comando* comando = procuraComando(nomeComando);
    if (comando == nullptr) {
        saida << "Erro: nao existe o comando '" << nomeComando << "'.\n";
        return;
    }
    comando->ajuda(saida);
}

Fabrica& Interpretador::obtemFabrica() noexcept { return *fabrica; }

void Interpretador::criaFabrica(int linhas, int colunas, std::ostream& saida) {
    if (fabrica != nullptr) {
        saida << "Erro: ja existe uma fabrica.\n";
        return;
    }
    try {
        fabrica = new Fabrica(linhas, colunas);
        saida << "Fabrica criada: " << linhas << " x " << colunas << ".\n";
        mostraFabrica(saida);
    } catch (const std::exception& erro) {
        saida << "Erro ao criar fabrica: " << erro.what() << '\n';
    }
}

void Interpretador::carregaFabrica(const std::string& caminho, std::ostream& saida) {
    if (fabrica != nullptr) {
        saida << "Erro: ja existe uma fabrica.\n";
        return;
    }
    try {
        fabrica = new Fabrica(caminho);
        saida << "Fabrica carregada de '" << caminho << "'.\n";
        mostraFabrica(saida);
    } catch (const std::exception& erro) {
        saida << "Erro ao carregar fabrica: " << erro.what() << '\n';
    }
}

void Interpretador::consultaPosicoes(Coordenada centro, int raio,
                                   std::ostream& saida) const {
    VistaFabrica vista;
    vista.consultaPosicoes(*fabrica, centro, raio, saida);
}

void Interpretador::mostraEstado(std::ostream& saida) const {
    VistaFabrica vista;
    vista.mostraEstado(*fabrica, saida);
}

void Interpretador::mostraFabrica(std::ostream& saida) const {
    if (fabrica == nullptr) return;
    const int alturaMapa = fabrica->obtemLinhas() + 3;
    const int altura = alturaMapa > VistaFabrica::alturaPainel ? alturaMapa : VistaFabrica::alturaPainel;
    Ecra ecra(altura, Settings::ecra_max_colunas);
    VistaFabrica vista;
    vista.desenha(*fabrica, ecra);
    saida << ecra;
}

void Interpretador::termina() noexcept { terminar = true; }
bool Interpretador::terminou() const noexcept { return terminar; }

void Interpretador::grava(const std::string& nome, std::ostream& saida) {
    salvaguardas.insert_or_assign(nome, *fabrica);
    saida << "Fabrica guardada em '" << nome << "'.\n";
}

void Interpretador::recupera(const std::string& nome, std::ostream& saida) {
    const auto it = salvaguardas.find(nome);
    if (it == salvaguardas.end()) {
        saida << "Erro: nao existe uma copia com o nome '" << nome << "'.\n";
        return;
    }
    *fabrica = it->second;
    saida << "Fabrica recuperada de '" << nome << "'.\n";
    mostraFabrica(saida);
}
