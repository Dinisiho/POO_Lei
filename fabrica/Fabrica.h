#ifndef FABRICA_H
#define FABRICA_H

#include "../settings/Settings.h"
#include "../itens/Item.h"
#include "../engenheiros/Engenheiro.h"
#include <array>
#include <string>
#include <vector>

class Posicao;
class Maquina;

class Fabrica {
public:
    Fabrica(int nLinhas, int nColunas);
    explicit Fabrica(const std::string& caminhoMapa);
    ~Fabrica();

    Fabrica(const Fabrica&) = delete;
    Fabrica& operator=(const Fabrica&) = delete;

    int obtemLinhas() const;
    int obtemColunas() const;
    int obtemCreditos() const;
    long long obtemInstante() const;
    int obtemNumeroMaquinas() const;
    long long obtemEnvios(Item::Tipo tipo) const;
    const std::vector<Engenheiro>& obtemEngenheiros() const;
    std::string localizaMaquina(const Maquina* maquina) const;
    const std::vector<std::string>& obtemEventos() const;
    bool contem(int linha, int coluna) const;

    Posicao& obtemPosicao(int linha, int coluna);
    const Posicao& obtemPosicao(int linha, int coluna) const;

    // Devolvem uma string vazia no sucesso ou a mensagem de erro na falha.
    std::string compra(char tipo, int linha, int coluna, char direcao);
    std::string vende(int linha, int coluna);
    std::string roda(int linha, int coluna, char direcao);
    std::string melhora(int linha, int coluna);
    std::string contrata(const std::string& nome);
    std::string atribui(int id, int linha, int coluna);
    std::string despede(int id);
    void avanca();

private:
    int linhas;
    int colunas;
    int creditos;
    long long instante = 0;
    int numeroMaquinas = 0;
    std::vector<std::string> eventos;
    std::vector<Engenheiro> engenheiros;
    std::array<long long, static_cast<int>(Item::Tipo::Total)> envios{};

    Posicao* posicoes[Settings::fabrica_max_linhas][Settings::fabrica_max_colunas]{};

    void registaEvento(int linha, int coluna, const std::string& descricao);
    void validaDimensoes() const;
    void criaTerrenos(const char mapa[][Settings::fabrica_max_colunas]);
    void libertaRecursos();
    void atualizaEngenheiros();
    void verificaSaldo();
};

#endif
