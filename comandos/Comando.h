#ifndef COMANDO_H
#define COMANDO_H

#include "../posicao/Coordenada.h"
#include <cstddef>
#include <iosfwd>
#include <string>
#include <vector>

class Interpretador;

class Comando {
public:
    virtual ~Comando() = default;

    const std::string& nome() const noexcept;
    const std::string& sintaxe() const noexcept;
    virtual bool valida(const std::string& argumentos, std::ostream& erros) const = 0;
    virtual void executa(Interpretador& interpretador, const std::string& argumentos,
                        std::ostream& saida) const = 0;
    virtual void ajuda(std::ostream& saida) const;
    virtual bool exigeFabrica() const noexcept;

protected:
    Comando(const std::string& nome, const std::string& sintaxe, const std::string& detalheAjuda);

    static void apresentaResultado(Interpretador& interpretador, const std::string& erro,
                                   const std::string& confirmacao, std::ostream& saida);
    static std::vector<std::string> separa(const std::string& argumentos);
    static bool numeroInteiro(const std::string& texto, int& numero);
    static bool lePosicao(const std::string& texto, Coordenada& destino) noexcept;
    static bool posicaoValida(const std::string& texto) noexcept;
    static bool direcaoValida(const std::string& texto) noexcept;
    static bool tipoMaquinaValido(const std::string& texto);
    static bool quantidadeValida(const std::vector<std::string>& parametros,
                                std::size_t minimo, std::size_t maximo, std::ostream& erros);
private:
    std::string nomeComando;
    std::string sintaxeComando;
    std::string detalheAjuda;
};

#endif
