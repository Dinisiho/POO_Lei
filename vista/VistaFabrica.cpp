#include "VistaFabrica.h"
#include "../ecra/Ecra.h"
#include "../fabrica/Fabrica.h"
#include "../maquinas/Maquina.h"
#include "../posicao/Posicao.h"
#include "../terreno/Terreno.h"

#include <cstddef>
#include <ostream>
#include <span>
#include <string>

namespace {
    void mostraAssociacoes(const Fabrica& fabrica, Coordenada posicao, std::ostream& saida) {
        saida << " | engenheiros:";
        bool encontrou = false;
        for (const auto& [id, engenheiro] : fabrica.obtemEngenheiros()) {
            (void)id;
            if (!engenheiro.estaAssociado() || engenheiro.obtemPosicaoMaquina() != posicao) continue;
            saida << " " << engenheiro.obtemId() << " (" << engenheiro.obtemNome() << ")";
            encontrou = true;
        }
        if (!encontrou) saida << " nenhum";
    }
}

void VistaFabrica::desenha(const Fabrica& fabrica, Ecra& ecra) const {
    ecra.limpa();
    const int nLinhas = fabrica.obtemLinhas();
    const int nColunas = fabrica.obtemColunas();

    const int alturaMapa = nLinhas + 3;
    const int larguraMapa = nColunas + 4;

    ecra.desenhaMoldura(0, 0, alturaMapa, larguraMapa);
    for (int coluna = 0; coluna < nColunas; ++coluna) {
        ecra.escreve(1, coluna + 2, char('A' + coluna));
    }
    for (int linha = 0; linha < nLinhas; ++linha) {
        ecra.escreve(linha + 2, 1, char('A' + linha));
        for (int coluna = 0; coluna < nColunas; ++coluna) {
            const Posicao& posicao = fabrica[Coordenada(linha, coluna)];
            const Maquina* maquina = posicao.obtemMaquina();
            ecra.escreve(linha + 2, coluna + 2, maquina != nullptr
                ? maquina->obtemSimbolo() : posicao.obtemTerreno().obtemSimbolo());
        }
    }

    const int painelLinha = 0;
    const int painelColuna = larguraMapa + 2;
    const int larguraPainel = ecra.obtemColunas() - painelColuna;

    const int alturaPainelEfetiva = ecra.obtemLinhas();
    if (alturaPainelEfetiva < alturaPainel || larguraPainel < 5) return;
    ecra.desenhaMoldura(painelLinha, painelColuna, alturaPainelEfetiva, larguraPainel);
    const int texto = painelColuna + 2;
    const std::size_t larguraTexto = static_cast<std::size_t>(larguraPainel - 4);
    ecra.escreve(1, texto, ("Instante: " + std::to_string(fabrica.obtemInstante())).substr(0, larguraTexto));
    ecra.escreve(2, texto, ("Creditos: " + std::to_string(fabrica.obtemCreditos())).substr(0, larguraTexto));
    ecra.escreve(3, texto, ("Maquinas: " + std::to_string(fabrica.obtemNumeroMaquinas())).substr(0, larguraTexto));
    ecra.escreve(4, texto, ("Engenheiros: " + std::to_string(fabrica.obtemEngenheiros().size())).substr(0, larguraTexto));
    ecra.escreve(6, texto, std::string("No ultimo instante:").substr(0, larguraTexto));

    const Fabrica::ResumoInstante& resumo = fabrica.obtemResumo();
    ecra.escreve(7, texto, ("Operacoes: " + std::to_string(resumo.operacoes) +
        " | Entregas: " + std::to_string(resumo.entregas)).substr(0, larguraTexto));
    ecra.escreve(8, texto, ("Bloqueios: " + std::to_string(resumo.bloqueios) +
        " | Depositos esgotados: " + std::to_string(resumo.depositosEsgotados)).substr(0, larguraTexto));
    ecra.escreve(9, texto, ("Envios: " + std::to_string(resumo.envios) +
        " (+" + std::to_string(resumo.creditosEnvios) + " creditos)").substr(0, larguraTexto));
    const std::span<const std::string> eventos = fabrica.obtemEventos();
    const std::size_t linhasEventos = static_cast<std::size_t>(alturaPainelEfetiva - 11);
    if (eventos.empty()) {
        ecra.escreve(10, texto, std::string("Sem eventos").substr(0, larguraTexto));
    } else if (eventos.size() <= linhasEventos) {
        for (std::size_t i = 0; i < eventos.size(); ++i) {
            ecra.escreve(10 + int(i), texto, eventos[i].substr(0, larguraTexto));
        }
    } else {
        for (std::size_t i = 0; i + 1 < linhasEventos; ++i) {
            ecra.escreve(10 + int(i), texto, eventos[i].substr(0, larguraTexto));
        }
        const std::size_t restantes = eventos.size() - (linhasEventos - 1);
        ecra.escreve(10 + int(linhasEventos - 1), texto,
            ("+ " + std::to_string(restantes) + " eventos (estado)").substr(0, larguraTexto));
    }
}

void VistaFabrica::mostraEstado(const Fabrica& fabrica, std::ostream& saida) const {
    saida << "Instante: " << fabrica.obtemInstante()
          << "\nCreditos: " << fabrica.obtemCreditos()
          << "\nMaquinas: " << fabrica.obtemNumeroMaquinas() << '\n';
    for (int i = 0; i < fabrica.obtemLinhas(); ++i) {
        for (int j = 0; j < fabrica.obtemColunas(); ++j) {
            const Coordenada coord(i, j);
            const Maquina* maquina = fabrica[coord].obtemMaquina();
            if (maquina == nullptr) continue;
            saida << coord << ": ";
            maquina->descreve(saida, false);
            mostraAssociacoes(fabrica, coord, saida);
            saida << '\n';
        }
    }
    saida << "Engenheiros: " << fabrica.obtemEngenheiros().size() << '\n';
    for (const auto& [id, engenheiro] : fabrica.obtemEngenheiros()) {
        (void)id;
        saida << "  " << engenheiro << '\n';
    }
    saida << "Itens enviados com sucesso:\n";
    for (int i = 1; i < int(Item::Tipo::Total); ++i) {
        const Item* modelo = Item::prototipo(Item::Tipo(i));
        if (modelo == nullptr) continue;
        saida << "  " << modelo->obtemNome() << ": " << fabrica.obtemEnvios(Item::Tipo(i)) << '\n';
    }
    saida << "Eventos do ultimo instante:\n";
    const std::span<const std::string> eventos = fabrica.obtemEventos();
    if (eventos.empty()) saida << "  Sem eventos\n";
    for (const std::string& evento : eventos) saida << "  " << evento << '\n';
}

bool VistaFabrica::consultaPosicoes(const Fabrica& fabrica, Coordenada centro,
                                   int raio, std::ostream& saida) const {
    if (!fabrica.contem(centro) || raio < 0) {
        saida << "Posicao ou raio invalido.\n";
        return false;
    }

    for (int i = 0; i < fabrica.obtemLinhas(); ++i) {
        for (int j = 0; j < fabrica.obtemColunas(); ++j) {
            const Coordenada coord(i, j);
            if (coord.distanciaTabuleiro(centro) > raio) continue;

            const Posicao& posicao = fabrica[coord];
            saida << coord << ": " << posicao.obtemTerreno();
            const Maquina* maquina = posicao.obtemMaquina();
            if (maquina != nullptr) {
                saida << " | ";
                maquina->descreve(saida, true);
                mostraAssociacoes(fabrica, coord, saida);
            }
            saida << '\n';
        }
    }
    return true;
}
