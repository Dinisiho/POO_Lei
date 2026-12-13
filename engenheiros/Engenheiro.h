#ifndef ENGENHEIRO_H
#define ENGENHEIRO_H

#include "../posicao/Coordenada.h"
#include <iosfwd>
#include <string>

class Engenheiro {
public:
    explicit Engenheiro(const std::string& nome);
    Engenheiro(const Engenheiro&) = default;
    Engenheiro(Engenheiro&&) noexcept = default;
    Engenheiro& operator=(const Engenheiro&) = delete;
    Engenheiro& operator=(Engenheiro&&) = delete;
    int obtemId() const noexcept;
    const std::string& obtemNome() const noexcept;
    bool estaAssociado() const noexcept;
    Coordenada obtemPosicaoMaquina() const noexcept;
    void atribui(Coordenada posicao) noexcept;
    void liberta() noexcept;

private:
    static int proximoId;
    const int id;
    std::string nome;
    bool associado = false;
    Coordenada posicaoMaquina;
};

std::ostream& operator<<(std::ostream& saida, const Engenheiro& engenheiro);

#endif
