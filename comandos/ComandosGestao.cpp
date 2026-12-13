#include "ComandosGestao.h"
#include "Interpretador.h"
#include "../fabrica/Fabrica.h"

#include <ostream>
#include <string>
#include <vector>

ComandoContrata::ComandoContrata()
    : Comando("contrata", "contrata <nome>",
        "  nome: uma palavra para identificar o engenheiro.\n"
        "  Contrata um engenheiro livre, com ID unico e salario por instante. O nome pode repetir-se.\n"
        "  Falha sem fabrica ou sem creditos suficientes.\n"
        "  Exemplo: contrata joaquim\n") {}

bool ComandoContrata::valida(const std::string& argumentos, std::ostream& erros) const {
    return quantidadeValida(separa(argumentos), 1, 1, erros);
}

ComandoAtribui::ComandoAtribui()
    : Comando("atribui", "atribui <id> <lc>",
        "  id: numero inteiro positivo do engenheiro; lc: posicao.\n"
        "  Associa o engenheiro a uma maquina da fabrica, retirando-o da anterior, se existir.\n"
        "  Falha sem fabrica, engenheiro ou maquina validos.\n"
        "  Exemplo: atribui 2 hr\n") {}

bool ComandoAtribui::valida(const std::string& argumentos, std::ostream& erros) const {
    const std::vector<std::string> p = separa(argumentos);
    if (!quantidadeValida(p, 2, 2, erros)) return false;
    int id;
    if (!numeroInteiro(p[0], id) || id <= 0 || !posicaoValida(p[1])) {
        erros << "Erro: ID ou posicao invalido.\n";
        return false;
    }
    return true;
}

ComandoDespede::ComandoDespede()
    : Comando("despede", "despede <id>",
        "  id: numero inteiro positivo do engenheiro.\n"
        "  Remove o engenheiro da fabrica e deixa de pagar salario.\n"
        "  Falha sem fabrica ou com identificador inexistente.\n"
        "  Exemplo: despede 2\n") {}

bool ComandoDespede::valida(const std::string& argumentos, std::ostream& erros) const {
    const std::vector<std::string> p = separa(argumentos);
    if (!quantidadeValida(p, 1, 1, erros)) return false;
    int id;
    if (!numeroInteiro(p[0], id) || id <= 0) {
        erros << "Erro: ID deve ser inteiro positivo.\n";
        return false;
    }
    return true;
}

ComandoGrava::ComandoGrava()
    : Comando("grava", "grava <nome>",
        "  nome: identificador da copia da fabrica em memoria.\n"
        "  Guarda em memoria uma copia independente da fabrica, sem associacoes dos engenheiros.\n"
        "  Substitui a copia anterior se o nome ja existir.\n"
        "  Falha sem fabrica ou com parametros invalidos.\n"
        "  Exemplo: grava antes\n") {}

bool ComandoGrava::valida(const std::string& argumentos, std::ostream& erros) const {
    return quantidadeValida(separa(argumentos), 1, 1, erros);
}

ComandoRecupera::ComandoRecupera()
    : Comando("recupera", "recupera <nome>",
        "  nome: identificador de copia existente em memoria.\n"
        "  Recupera a copia sem a eliminar, deixando os engenheiros livres.\n"
        "  Falha sem fabrica, sem copia com o nome indicado ou com parametros invalidos.\n"
        "  Exemplo: recupera antes\n") {}

bool ComandoRecupera::valida(const std::string& argumentos, std::ostream& erros) const {
    return quantidadeValida(separa(argumentos), 1, 1, erros);
}

void ComandoContrata::executa(Interpretador& interpretador, const std::string& argumentos,
                              std::ostream& saida) const {
    const std::string erro = interpretador.obtemFabrica().contrata(separa(argumentos)[0]);
    apresentaResultado(interpretador, erro, "Engenheiro contratado.", saida);
}

void ComandoAtribui::executa(Interpretador& interpretador, const std::string& argumentos,
                             std::ostream& saida) const {
    const std::vector<std::string> p = separa(argumentos);
    int id = 0;
    numeroInteiro(p[0], id);
    Coordenada pos;
    lePosicao(p[1], pos);
    const std::string erro = interpretador.obtemFabrica().atribui(id, pos);
    apresentaResultado(interpretador, erro, "Engenheiro atribuido.", saida);
}

void ComandoDespede::executa(Interpretador& interpretador, const std::string& argumentos,
                             std::ostream& saida) const {
    int id = 0;
    numeroInteiro(separa(argumentos)[0], id);
    const std::string erro = interpretador.obtemFabrica().despede(id);
    apresentaResultado(interpretador, erro, "Engenheiro despedido.", saida);
}

void ComandoGrava::executa(Interpretador& interpretador, const std::string& argumentos,
                            std::ostream& saida) const {
    interpretador.grava(separa(argumentos)[0], saida);
}

void ComandoRecupera::executa(Interpretador& interpretador, const std::string& argumentos,
                               std::ostream& saida) const {
    interpretador.recupera(separa(argumentos)[0], saida);
}
