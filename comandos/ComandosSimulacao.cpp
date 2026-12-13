#include "ComandosSimulacao.h"
#include "Interpretador.h"
#include "../fabrica/Fabrica.h"

#include <ostream>
#include <string>
#include <vector>

ComandoCompra::ComandoCompra()
    : Comando("compra", "compra <tipo> <lc> <dir>",
        "  tipo: p perfuradora, t transportador, r refinaria, o oficina, s silo, l lancador.\n"
        "  lc: duas letras (linha e coluna); dir: c cima, b baixo, e esquerda, d direita.\n"
        "  Coloca a maquina e desconta o custo definido em Settings.\n"
        "  Falha sem fabrica, sem saldo ou com posicao fora do mapa, ocupada ou cratera.\n"
        "  Exemplo: compra t ce d\n") {}

bool ComandoCompra::valida(const std::string& argumentos, std::ostream& erros) const {
    const std::vector<std::string> p = separa(argumentos);
    if (!quantidadeValida(p, 3, 3, erros)) return false;
    if (!tipoMaquinaValido(p[0]) || !posicaoValida(p[1]) || !direcaoValida(p[2])) {
        erros << "Erro: tipo, posicao ou direcao invalido.\n";
        return false;
    }
    return true;
}

void ComandoCompra::executa(Interpretador& interpretador, const std::string& argumentos,
                            std::ostream& saida) const {
    const std::vector<std::string> p = separa(argumentos);
    Coordenada pos;
    lePosicao(p[1], pos);
    const std::string erro = interpretador.obtemFabrica().compra(p[0][0], pos, p[2][0]);
    apresentaResultado(interpretador, erro, "Maquina comprada.", saida);
}

ComandoVende::ComandoVende()
    : Comando("vende", "vende <lc>",
        "  lc: duas letras (linha e coluna).\n"
        "  Remove a maquina e os seus itens e devolve a percentagem do custo de Settings.\n"
        "  O valor devolvido e arredondado por defeito para creditos inteiros.\n"
        "  Falha sem fabrica, com posicao fora do mapa ou sem maquina nessa posicao.\n"
        "  Exemplo: vende ce\n") {}

bool ComandoVende::valida(const std::string& argumentos, std::ostream& erros) const {
    const std::vector<std::string> p = separa(argumentos);
    if (!quantidadeValida(p, 1, 1, erros)) return false;
    if (!posicaoValida(p[0])) {
        erros << "Erro: posicao invalida.\n";
        return false;
    }
    return true;
}

void ComandoVende::executa(Interpretador& interpretador, const std::string& argumentos,
                           std::ostream& saida) const {
    const std::vector<std::string> p = separa(argumentos);
    Coordenada pos;
    lePosicao(p[0], pos);
    const std::string erro = interpretador.obtemFabrica().vende(pos);
    apresentaResultado(interpretador, erro, "Maquina vendida.", saida);
}

ComandoRoda::ComandoRoda()
    : Comando("roda", "roda <lc> <dir>",
        "  lc: duas letras (linha e coluna); dir: c cima, b baixo, e esquerda, d direita.\n"
        "  Muda a direcao de saida. Falha sem fabrica ou sem maquina na posicao indicada.\n"
        "  Exemplo: roda ce b\n") {}

bool ComandoRoda::valida(const std::string& argumentos, std::ostream& erros) const {
    const std::vector<std::string> p = separa(argumentos);
    if (!quantidadeValida(p, 2, 2, erros)) return false;
    if (!posicaoValida(p[0]) || !direcaoValida(p[1])) {
        erros << "Erro: posicao ou direcao invalida.\n";
        return false;
    }
    return true;
}

void ComandoRoda::executa(Interpretador& interpretador, const std::string& argumentos,
                          std::ostream& saida) const {
    const std::vector<std::string> p = separa(argumentos);
    Coordenada pos;
    lePosicao(p[0], pos);
    const std::string erro = interpretador.obtemFabrica().roda(pos, p[1][0]);
    apresentaResultado(interpretador, erro, "Direcao atualizada.", saida);
}

ComandoAvanca::ComandoAvanca()
    : Comando("avanca", "avanca [n]",
        "  n: inteiro positivo opcional (por omissao: 1).\n"
        "  Executa n instantes, com atuacao das maquinas e novo ecra em cada um.\n"
        "  Falha sem fabrica, com n invalido ou com argumentos a mais.\n"
        "  Exemplo: avanca 10\n") {}

bool ComandoAvanca::valida(const std::string& argumentos, std::ostream& erros) const {
    const std::vector<std::string> p = separa(argumentos);
    if (!quantidadeValida(p, 0, 1, erros)) return false;
    int n;
    if (!p.empty() && (!numeroInteiro(p[0], n) || n <= 0)) {
        erros << "Erro: numero de instantes deve ser inteiro positivo.\n";
        return false;
    }
    return true;
}

void ComandoAvanca::executa(Interpretador& interpretador, const std::string& argumentos,
                            std::ostream& saida) const {
    const std::vector<std::string> p = separa(argumentos);
    int n = 1;
    if (!p.empty()) numeroInteiro(p[0], n);
    for (int i = 0; i < n; ++i) {
        interpretador.obtemFabrica().avanca();
        interpretador.mostraFabrica(saida);
    }
}

ComandoEstado::ComandoEstado()
    : Comando("estado", "estado",
        "  Sem parametros. Lista instante, saldo, maquinas com posicao, direcao e conteudo,\n"
        "  engenheiros e associacoes, envios com sucesso por tipo e eventos recentes.\n"
        "  Falha sem fabrica ou com argumentos a mais.\n"
        "  Exemplo: estado\n") {}

bool ComandoEstado::valida(const std::string& argumentos, std::ostream& erros) const {
    return quantidadeValida(separa(argumentos), 0, 0, erros);
}

void ComandoEstado::executa(Interpretador& interpretador, const std::string&,
                            std::ostream& saida) const {
    interpretador.mostraEstado(saida);
}

ComandoMelhora::ComandoMelhora()
    : Comando("melhora", "melhora <lc>",
        "  lc: posicao de duas letras minusculas.\n"
        "  Melhora a maquina e desconta o custo definido em Settings.\n"
        "  Reduz a perda na perfuradora, silo e lancador, ou a duracao da oficina.\n"
        "  Falha sem fabrica, maquina, saldo ou melhoria disponivel.\n"
        "  Exemplo: melhora hi\n") {}

bool ComandoMelhora::valida(const std::string& argumentos, std::ostream& erros) const {
    const std::vector<std::string> p = separa(argumentos);
    if (!quantidadeValida(p, 1, 1, erros)) return false;
    if (!posicaoValida(p[0])) {
        erros << "Erro: posicao invalida.\n";
        return false;
    }
    return true;
}

void ComandoMelhora::executa(Interpretador& interpretador, const std::string& argumentos,
                            std::ostream& saida) const {
    const std::vector<std::string> p = separa(argumentos);
    Coordenada pos;
    lePosicao(p[0], pos);
    const std::string erro = interpretador.obtemFabrica().melhora(pos);
    apresentaResultado(interpretador, erro, "Maquina melhorada.", saida);
}
