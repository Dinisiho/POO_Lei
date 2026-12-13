#include "Ecra.h"
#include <cstddef>
#include <ostream>

Ecra::Ecra(int nLinhas, int nColunas)
    : linhasUsadas(nLinhas),
      colunasUsadas(nColunas),
      cursorLinha(0),
      cursorColuna(0) {

    if (linhasUsadas < 1)
        linhasUsadas = 1;

    if (linhasUsadas > Settings::ecra_max_linhas)
        linhasUsadas = Settings::ecra_max_linhas;

    if (colunasUsadas < 1)
        colunasUsadas = 1;

    if (colunasUsadas > Settings::ecra_max_colunas)
        colunasUsadas = Settings::ecra_max_colunas;

    limpa();
}


void Ecra::limpa() {
    for (int i = 0; i < Settings::ecra_max_linhas; ++i) {
        for (int j = 0; j < Settings::ecra_max_colunas; ++j) {
            buffer[i][j] = ' ';
        }
    }

    cursorLinha = 0;
    cursorColuna = 0;
}

void Ecra::posiciona(int linha, int coluna) {
    cursorLinha = linha;
    cursorColuna = coluna;
}

void Ecra::escreve(char caracter) {
    if (cursorLinha < 0 || cursorLinha >= linhasUsadas || cursorColuna >= colunasUsadas)
        return;

    if (cursorColuna >= 0) {
        buffer[cursorLinha][cursorColuna] = caracter;
    }

    ++cursorColuna;

    if (cursorColuna >= colunasUsadas) {
        cursorColuna = 0;
        ++cursorLinha;
    }
}

void Ecra::escreve(const std::string& texto) {
    for (char caracter : texto) {
        // Tratar a mudança de linha
        if (caracter == '\n') {
            cursorColuna = 0;
            if (cursorLinha < linhasUsadas) {
                ++cursorLinha;
            }
        } else {
            escreve(caracter);
        }
    }
}

void Ecra::escreve(int linha, int coluna, char caracter) {
    if (!posicaoValida(linha, coluna))
        return;

    posiciona(linha, coluna);
    escreve(caracter);
}

void Ecra::escreve(int linha, int coluna, const std::string& texto) {
    posiciona(linha, coluna);
    escreve(texto);
}

void Ecra::desenhaMoldura(int linha, int coluna, int altura, int largura) {
    if (altura <= 0 || largura <= 0 || linha >= linhasUsadas || coluna >= colunasUsadas)
        return;

    const long long ultimaLinha = static_cast<long long>(linha) + (altura - 1);
    const long long ultimaColuna = static_cast<long long>(coluna) + (largura - 1);


    for (int j = 0; j < colunasUsadas; ++j) {
        if (linha >= 0 && linha < linhasUsadas &&
            j >= coluna && j <= ultimaColuna) {
            if (j == coluna || j == ultimaColuna)
                buffer[linha][j] = '+';
            else
                buffer[linha][j] = '-';
        }

        if (ultimaLinha >= 0 && ultimaLinha < linhasUsadas &&
            j >= coluna && j <= ultimaColuna) {
            if (j == coluna || j == ultimaColuna)
                buffer[ultimaLinha][j] = '+';
            else
                buffer[ultimaLinha][j] = '-';
        }
    }

    for (int i = 0; i < linhasUsadas; ++i) {
        if (i > linha && i < ultimaLinha) {
            if (coluna >= 0 && coluna < colunasUsadas)
                buffer[i][coluna] = '|';

            if (ultimaColuna >= 0 && ultimaColuna < colunasUsadas)
                buffer[i][ultimaColuna] = '|';
        }
    }
}

void Ecra::mostra(std::ostream& saida) const {
    std::string texto;
    texto.reserve(static_cast<std::size_t>(linhasUsadas) *
                  static_cast<std::size_t>(colunasUsadas + 1));
    for (int i = 0; i < linhasUsadas; ++i) {
        texto.append(buffer[i], static_cast<std::size_t>(colunasUsadas));
        texto.push_back('\n');
    }
    saida << texto;
}

int Ecra::obtemLinhas() const noexcept {
    return linhasUsadas;
}

int Ecra::obtemColunas() const noexcept {
    return colunasUsadas;
}

bool Ecra::posicaoValida(int linha, int coluna) const noexcept {
    return linha >= 0 &&
        linha < linhasUsadas &&
        coluna >= 0 &&
        coluna < colunasUsadas;
}

std::ostream& operator<<(std::ostream& saida, const Ecra& ecra) {
    ecra.mostra(saida);
    return saida;
}
