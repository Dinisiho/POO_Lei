"""Testes de integracao do executavel, sem dependencias externas."""
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

EXECUTAVEL = str(Path(sys.argv.pop(1)).resolve())
PERFIL = sys.argv.pop(1) if len(sys.argv) > 1 else "normal"


def simula(mapa, comandos, extras=None):
    with tempfile.TemporaryDirectory() as pasta:
        raiz = Path(pasta)
        (raiz / "mapa.txt").write_text(mapa, encoding="utf-8")
        for nome, conteudo in (extras or {}).items():
            (raiz / nome).write_text(conteudo, encoding="utf-8")
        resultado = subprocess.run(
            [EXECUTAVEL], input="\n".join(comandos + ["fim", ""]),
            text=True, capture_output=True, cwd=raiz, timeout=30,
            env=os.environ.copy(),
        )
        if resultado.returncode or resultado.stderr:
            raise AssertionError(
                f"Saida={resultado.returncode}\n{resultado.stderr}\n{resultado.stdout[-3000:]}"
            )
        return resultado.stdout


def estados(saida):
    return saida.split("Instante: ")[1:]


@unittest.skipUnless(PERFIL == "normal", "perfil normal")
class TestesBase(unittest.TestCase):
    def test_comandos_e_validacoes(self):
        out = simula("2 3\n.#%\n...\n", [
            "ajuda", "compra p aa d", "fabrica 1 1", "carrega mau.txt",
            "carrega mapa.txt", "fabrica 10 10", "compra t ab d",
            "compra x aa d", "compra t zz d", "compra t aa d",
            "compra t aa d", "roda aa c", "avanca 0", "lposicao aa -1",
            "executa ordens.txt", "recupera inexistente", "estado",
        ], {"mau.txt": "2 2\n..\n.x\n", "ordens.txt": "vende aa\n"})
        for nome in ("fabrica", "carrega", "avanca", "compra", "vende", "roda",
                     "melhora", "contrata", "atribui", "despede", "estado",
                     "lposicao", "grava", "recupera", "executa", "ajuda", "fim"):
            self.assertIn("  " + nome, out)
        for erro in ("cria primeiro uma fabrica", "posicoes suficientes",
                     "caracter de terreno invalido", "ja existe uma fabrica",
                     "cratera", "tipo, posicao ou direcao invalido",
                     "Posicao fora da fabrica", "ja tem uma maquina",
                     "numero de instantes deve ser inteiro positivo",
                     "posicao ou raio invalido", "nao existe uma copia"):
            self.assertIn(erro, out)
        self.assertIn("Creditos: 997\nMaquinas: 0", out)
        self.assertNotIn("(Pendente)", out)

    def test_engenheiros_e_salvaguardas(self):
        out = simula("1 4\n%...\n", [
            "carrega mapa.txt", "compra p aa d", "compra l ab d",
            "contrata ana", "contrata ana", "atribui 1 aa", "atribui 2 aa",
            "lposicao aa", "grava x", "atribui 1 ab", "vende aa", "estado",
            "recupera x", "estado", "lposicao aa", "despede 1",
            "contrata novo", "estado", "recupera x", "estado",
            "grava x", "recupera x",
        ])
        self.assertIn("progresso: 0/1", out)
        self.assertIn("progresso: 0/3", out)
        self.assertIn("1 ana | ab", out)
        self.assertIn("2 ana | livre", out)
        self.assertIn("1 ana | livre", out)
        self.assertIn("3 novo | livre", out)
        self.assertIn("Creditos: 720\nMaquinas: 2", out)
        self.assertEqual(out.count("Fabrica recuperada de 'x'."), 3)
        self.assertNotIn("Erro:", out)

    def test_melhorias_ate_limite(self):
        out = simula("1 4\n%...\n", [
            "carrega mapa.txt", "compra p aa d", "compra s ab d",
            "compra l ac d", "compra o ad d",
            *["melhora aa"] * 5, *["melhora ab"] * 5,
            *["melhora ac"] * 4, *["melhora ad"] * 2,
            "lposicao aa 3", "estado",
        ])
        self.assertIn("Creditos: 135\nMaquinas: 4", out)
        self.assertEqual(out.count("A maquina nao tem melhoria disponivel."), 4)
        self.assertIn("perda: 0%", out)
        self.assertIn("perda por instante: 0%", out)
        self.assertIn("melhorias: 1/1", out)
        self.assertIn("duracao: 4", out)

    def test_salarios_e_abandono(self):
        out = simula("1 1\n.\n", [
            "carrega mapa.txt", *["contrata ana"] * 19, "avanca 3", "estado",
        ])
        self.assertIn("Creditos: -7\nMaquinas: 0", out)
        self.assertIn("Engenheiros: 0\nItens enviados", out)
        self.assertIn("Todos os engenheiros abandonaram a fabrica", out)

    def test_mapa_maximo_e_execucao_aninhada(self):
        out = simula("26 26\n" + ("." * 26 + "\n") * 26, [
            "executa a.txt", "lposicao zz 100", "estado",
        ], {"a.txt": "carrega mapa.txt\nexecuta b.txt\n",
            "b.txt": "executa a.txt\ncompra t zz e\n"})
        self.assertIn("execucao recursiva", out)
        self.assertIn("zz: Solo | Transportador", out)
        self.assertIn("Creditos: 995\nMaquinas: 1", out)


@unittest.skipUnless(PERFIL == "determinista", "perfil determinista")
class TestesProducao(unittest.TestCase):
    def test_cadeia_e_tempo(self):
        out = simula("1 5\n%....\n", [
            "carrega mapa.txt", "compra p aa d", "compra t ab d",
            "compra t ac d", "compra r ad d", "compra l ae d",
            "avanca 3", "lposicao aa 4", "avanca", "lposicao aa 4",
            "avanca", "lposicao aa 4", "avanca", "lposicao aa 4",
            "avanca 4", "lposicao aa 4", "avanca 2", "estado",
        ])
        self.assertIn("aa: Deposito de minerio de ferro", out)
        self.assertIn("ab: Solo | Transportador | direcao: d | custo de compra: 5 | Minerio de ferro", out)
        self.assertIn("ac: Solo | Transportador | direcao: d | custo de compra: 5 | Minerio de ferro", out)
        self.assertIn("ad: Solo | Refinaria | direcao: d | custo de compra: 150 | Minerio de ferro", out)
        self.assertIn("progresso: 4/4 | produto pronto", out)
        self.assertIn("Placa de ferro: 1", out)
        self.assertIn("Creditos: 1668\nMaquinas: 5", out)

    def test_oficina_e_recuperacao_durante_producao(self):
        out = simula("5 5\n..$..\n.....\n%....\n.....\n..~..\n", [
            "carrega mapa.txt", "compra p ca d", "compra r cb d",
            "compra p ac b", "compra r bc b", "compra p ec c",
            "compra r dc c", "compra o cc d", "compra l cd d",
            "avanca 16", "lposicao cc", "grava durante",
            "avanca 6", "estado", "recupera durante", "lposicao cc",
            "avanca 6", "estado",
        ])
        self.assertGreaterEqual(out.count("progresso: 1/5 | em producao"), 2)
        self.assertEqual(out.count("Kit de habitat: 1"), 2)
        self.assertNotIn("Erro:", out)

    def test_silo_independente_e_estatisticas(self):
        out = simula("1 3\n%..\n", [
            "carrega mapa.txt", "compra p aa d", "compra s ab d",
            "avanca 12", "lposicao ab", "grava s", "vende ab", "recupera s",
            "lposicao ab", "compra l ac d", "avanca 8", "estado",
            "recupera s", "lposicao ab", "estado",
        ])
        self.assertGreaterEqual(out.count("3 item(ns) | perda por instante: 0%"), 3)
        self.assertIn("Minerio de ferro: 2", out)
        self.assertIn("Minerio de ferro: 0", out)
        self.assertNotIn("Erro:", out)

    def test_aceleracao_engenheiros(self):
        out = simula("1 2\n%.\n", [
            "carrega mapa.txt", "compra p aa d", "compra l ab d",
            "contrata a", "contrata b", "atribui 1 aa", "atribui 2 aa",
            "avanca", "lposicao aa", "avanca", "lposicao ab",
            "despede 2", "atribui 1 ab", "lposicao aa", "lposicao ab",
        ])
        self.assertIn("progresso: 0/1", out)
        self.assertIn("progresso: 0/3", out)
        self.assertIn("recarga: 2/3", out)
        self.assertNotIn("Erro:", out)


@unittest.skipUnless(PERFIL == "perdas", "perfil perdas")
class TestesPerdas(unittest.TestCase):
    def test_silo_e_lancador_perdem_itens(self):
        out = simula("2 2\n%.\n%.\n", [
            "carrega mapa.txt", "compra p aa d", "compra l ab d",
            "compra p ba d", "compra s bb d", "avanca 10", "estado",
        ])
        self.assertIn("Perdeu Minerio de ferro no lancamento", out)
        self.assertIn("bb: Perdeu Minerio de ferro", out)
        self.assertIn("Minerio de ferro: 0", out)
        self.assertIn("Creditos: 1600\nMaquinas: 4", out)


@unittest.skipUnless(PERFIL == "extracao", "perfil extracao")
class TestePerdaExtracao(unittest.TestCase):
    def test_deposito_esgota_mesmo_com_perda_total(self):
        out = simula("1 2\n%.\n", [
            "carrega mapa.txt", "compra p aa d", "compra l ab d",
            "avanca 6", "lposicao aa", "estado",
        ])
        self.assertIn("Perdeu Minerio de ferro na extracao", out)
        self.assertIn("Deposito esgotado", out)
        self.assertIn("aa: Solo | Perfuradora", out)
        self.assertIn("Minerio de ferro: 0", out)
        self.assertIn("Creditos: 1820\nMaquinas: 2", out)


if __name__ == "__main__":
    unittest.main(verbosity=2)
