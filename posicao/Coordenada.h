#ifndef COORDENADA_H
#define COORDENADA_H

#include <iosfwd>
#include <string>

class Coordenada {
public:
    Coordenada() noexcept = default;
    Coordenada(int linha, int coluna) noexcept;

    int obtemLinha() const noexcept;
    int obtemColuna() const noexcept;
    int distanciaTabuleiro(const Coordenada& outra) const noexcept;
    std::string comoTexto() const;

    static bool tentaLer(const std::string& texto, Coordenada& destino) noexcept;

    Coordenada& operator+=(const Coordenada& deslocamento) noexcept;
    bool operator==(const Coordenada& outra) const noexcept;
    bool operator!=(const Coordenada& outra) const noexcept;
    bool operator<(const Coordenada& outra) const noexcept;

private:
    int linha = 0;
    int coluna = 0;
};

Coordenada operator+(Coordenada a, const Coordenada& b) noexcept;
std::ostream& operator<<(std::ostream& saida, const Coordenada& coord);

#endif
