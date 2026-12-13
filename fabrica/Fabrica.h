#ifndef FABRICA_H
#define FABRICA_H

#include "../itens/Item.h"
#include "../engenheiros/Engenheiro.h"
#include "../posicao/Coordenada.h"
#include "../posicao/Posicao.h"
#include <array>
#include <cstddef>
#include <map>
#include <span>
#include <string>
#include <vector>

class Fabrica {
public:
    struct ResumoInstante {
        int operacoes = 0;
        int entregas = 0;
        int bloqueios = 0;
        int depositosEsgotados = 0;
        int envios = 0;
        int creditosEnvios = 0;
    };

    Fabrica(int nLinhas, int nColunas);
    explicit Fabrica(const std::string& caminhoMapa);
    ~Fabrica() = default;

    Fabrica(const Fabrica& outra);
    Fabrica(Fabrica&& outra) noexcept;
    Fabrica& operator=(Fabrica outra) noexcept;

    int obtemLinhas() const noexcept;
    int obtemColunas() const noexcept;
    int obtemCreditos() const noexcept;
    long long obtemInstante() const noexcept;
    int obtemNumeroMaquinas() const noexcept;
    long long obtemEnvios(Item::Tipo tipo) const noexcept;
    const std::map<int, Engenheiro>& obtemEngenheiros() const noexcept;
    std::span<const std::string> obtemEventos() const noexcept;
    const ResumoInstante& obtemResumo() const noexcept;
    bool contem(Coordenada pos) const noexcept;

    const Posicao& obtemPosicao(Coordenada pos) const;
    const Posicao& operator[](Coordenada pos) const;

    // Devolvem uma string vazia no sucesso ou a mensagem de erro na falha.
    std::string compra(char tipo, Coordenada pos, char direcao);
    std::string vende(Coordenada pos);
    std::string roda(Coordenada pos, char direcao);
    std::string melhora(Coordenada pos);
    std::string contrata(const std::string& nome);
    std::string atribui(int id, Coordenada pos);
    std::string despede(int id);
    void avanca();

private:
    int linhas;
    int colunas;
    int creditos;
    long long instante = 0;
    int numeroMaquinas = 0;
    std::vector<std::string> eventos;
    ResumoInstante resumo;
    std::map<int, Engenheiro> engenheiros;
    std::array<long long, int(Item::Tipo::Total)> envios{};
    std::vector<Posicao> posicoes;

    std::size_t indice(Coordenada pos) const noexcept;
    Posicao& obtemPosicao(Coordenada pos);
    void registaEvento(Coordenada pos, const std::string& descricao);
    void validaDimensoes() const;
    void criaTerrenos(const std::vector<char>& mapa);
    void atualizaEngenheirosEm(Coordenada pos);
    void limpaEngenheirosNasMaquinas() noexcept;
    void verificaSaldo();
};

#endif
