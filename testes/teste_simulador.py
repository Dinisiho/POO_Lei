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
            destino = raiz / nome
            destino.parent.mkdir(parents=True, exist_ok=True)
            destino.write_text(conteudo, encoding="utf-8", newline="")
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


@unittest.skipUnless(PERFIL == "normal", "perfil normal")
class TestesBase(unittest.TestCase):
    def test_recursao_por_caminho_equivalente(self):
        out = simula("1 1\n.\n", [
            "carrega mapa.txt", "executa ordens.txt", "estado",
            "executa ./ordens.txt", "estado",
            "executa sub/../ordens.txt", "estado",
        ], {"ordens.txt": "executa ./ordens.txt\nexecuta .//ordens.txt\navanca\n",
            "sub/vazio.txt": ""})
        self.assertEqual(out.count("Erro: execucao recursiva"), 6)
        self.assertIn("Instante: 1\nCreditos: 1000", out)
        self.assertIn("Instante: 2\nCreditos: 1000", out)
        self.assertIn("Instante: 3\nCreditos: 1000", out)
        self.assertNotIn("Instante: 4\nCreditos:", out)

    def test_execucao_aninhada_recupera_apos_ficheiro_inexistente(self):
        out = simula("1 1\n.\n", [
            "carrega mapa.txt", "executa a.txt", "estado",
        ], {"a.txt": "executa inexistente.txt\nexecuta b.txt\navanca\n",
            "b.txt": "executa ./a.txt\navanca\n"})
        self.assertIn("nao foi possivel abrir o ficheiro 'inexistente.txt'", out)
        self.assertEqual(out.count("Erro: execucao recursiva"), 1)
        self.assertIn("Instante: 2\nCreditos: 1000", out)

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


    def test_associacoes_sem_acesso_privilegiado(self):
        out = simula("1 3\n%..\n", [
            "carrega mapa.txt", "compra p aa d", "compra l ab d",
            "contrata ana", "contrata bia", "atribui 1 aa", "atribui 1 aa",
            "lposicao aa", "atribui 2 aa", "lposicao aa",
            "grava x", "atribui 1 ab", "lposicao aa", "lposicao ab",
            "despede 2", "lposicao aa", "vende ab", "estado",
            "recupera x", "lposicao aa", "lposicao ab", "estado",
        ])
        self.assertIn("progresso: 0/2", out)
        self.assertIn("progresso: 0/1", out)
        self.assertIn("progresso: 0/3", out)
        self.assertIn("recarga: 0/3", out)
        self.assertIn("recarga: 0/4", out)
        self.assertIn("1 ana | livre", out)
        self.assertIn("2 bia | livre", out)
        self.assertNotIn("Erro:", out)

    def test_saldo_zero_imediato(self):
        out = simula("1 1\n.\n", [
            "carrega mapa.txt", *["contrata ana"] * 20,
            "avanca", "estado",
        ])
        self.assertIn("Creditos: 0\nMaquinas: 0", out)
        self.assertIn("Engenheiros: 0\nItens enviados", out)
        self.assertIn("Todos os engenheiros abandonaram a fabrica", out)
        self.assertNotIn("Salarios:", out)

    def test_geracao_aleatoria_com_quantidades_exatas(self):
        out = simula("1 1\n.\n", [
            "fabrica 5 5", "lposicao cc 10", "estado",
        ])
        linhas = [linha for linha in out.splitlines()
                  if len(linha) > 4 and linha[2:4] == ": "]
        self.assertEqual(sum("Cratera" in linha for linha in linhas), 5)
        self.assertEqual(sum("Deposito de minerio de ferro" in linha for linha in linhas), 8)
        self.assertEqual(sum("Deposito de silicio bruto" in linha for linha in linhas), 6)
        self.assertEqual(sum("Deposito de gelo" in linha for linha in linhas), 6)
        self.assertNotIn("Erro:", out)

    def test_substitui_salvaguarda(self):
        out = simula("1 2\n..\n", [
            "carrega mapa.txt", "compra t aa d", "grava x",
            "compra t ab e", "grava x", "vende aa",
            "recupera x", "estado", "vende ab",
            "recupera x", "estado",
        ])
        self.assertEqual(out.count("Creditos: 990\nMaquinas: 2"), 2)
        self.assertNotIn("Erro:", out)

    def test_perfuradora_em_solo_nao_avanca_progresso(self):
        out = simula("1 1\n.\n", [
            "carrega mapa.txt", "compra p aa d", "avanca 5", "lposicao aa",
        ])
        self.assertIn("aa: Solo | Perfuradora", out)
        self.assertIn("progresso: 0/3", out)
        self.assertNotIn("Extraiu", out)

    def test_progresso_limitado_ao_atribuir_engenheiros(self):
        out = simula("1 1\n.\n", [
            "carrega mapa.txt", "compra l aa d", "avanca 4",
            "contrata ana", "contrata bia", "atribui 1 aa", "atribui 2 aa",
            "lposicao aa",
        ])
        self.assertIn("recarga: 2/2", out)
        self.assertNotIn("recarga: 4/2", out)

    def test_abandono_prioritario_no_painel_apos_eventos_anteriores(self):
        out = simula("1 2\n%.\n", [
            "carrega mapa.txt", "compra p aa d", "avanca 4",
            *["contrata ana"] * 18,
        ])
        ultimo_ecra = out.rsplit("Engenheiro contratado.", 1)[-1]
        self.assertIn("Todos os engenheiros abandonaram a fabrica", ultimo_ecra)

    def test_executa_ficheiro_crlf(self):
        out = simula("1 2\n..\n", [
            "executa crlf.txt", "estado",
        ], {"crlf.txt": "carrega mapa.txt\r\ncompra t aa d\r\n"})
        self.assertIn("[crlf.txt:1] carrega mapa.txt\nFabrica carregada", out)
        self.assertIn("Creditos: 995\nMaquinas: 1", out)
        self.assertNotIn("\r", out)

    def test_painel_mostra_multiplos_eventos_em_fabrica_alta(self):
        mapa = "14 3\n" + ("...\n" * 14)
        out = simula(mapa, [
            "carrega mapa.txt", "contrata ana", "contrata bia",
            "avanca",
        ])
        # Painel cresce com a fabrica (17 linhas -> 6 linhas de eventos)
        self.assertIn("Salarios: -2 creditos", out)
        self.assertNotIn("+ 1 eventos", out)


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
        self.assertGreaterEqual(out.count("progresso: 2/5 | em producao"), 2)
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
        self.assertIn("progresso: 1/3", out)
        self.assertIn("recarga: 2/3", out)
        self.assertNotIn("Erro:", out)


    def test_periodo_e_deslocacao_em_sentidos_opostos(self):
        for mapa, origem, destino1, destino2, direcao in (
            ("1 4\n%...\n", "aa", "ab", "ac", "d"),
            ("1 4\n...%\n", "ad", "ac", "ab", "e"),
        ):
            with self.subTest(direcao=direcao):
                out = simula(mapa, [
                    "carrega mapa.txt", f"compra p {origem} {direcao}",
                    f"compra t {destino1} {direcao}",
                    f"compra t {destino2} {direcao}",
                    "avanca 3", "estado", "avanca", "estado",
                    "avanca", "estado", "avanca", "estado",
                ])
                partes = [parte.split("Eventos do ultimo instante:")[0]
                          for parte in out.split("Instante: ")
                          if "\nCreditos: " in parte]
                self.assertEqual(len(partes), 4)
                self.assertIn(f"{origem}: Perfuradora | direcao: {direcao} | Minerio de ferro", partes[0])
                self.assertIn(f"{destino1}: Transportador | direcao: {direcao} | vazio", partes[0])
                self.assertIn(f"{destino1}: Transportador | direcao: {direcao} | Minerio de ferro", partes[1])
                self.assertIn(f"{destino2}: Transportador | direcao: {direcao} | vazio", partes[1])
                self.assertIn(f"{destino2}: Transportador | direcao: {direcao} | Minerio de ferro", partes[2])
                self.assertIn(f"{origem}: Perfuradora | direcao: {direcao} | Minerio de ferro", partes[3])

    def test_copia_lancador_com_item_e_recarga(self):
        out = simula("1 2\n%.\n", [
            "carrega mapa.txt", "compra p aa d", "compra l ab d",
            "avanca 4", "grava x", "avanca", "estado",
            "recupera x", "lposicao ab", "avanca", "estado",
        ])
        self.assertIn("recarga: 4/4", out)
        self.assertEqual(out.count("Minerio de ferro: 1"), 2)
        self.assertEqual(out.count("Creditos: 1822\nMaquinas: 2"), 2)
        self.assertNotIn("Erro:", out)

    def test_silo_fifo_com_tipos_diferentes(self):
        out = simula("3 3\n.$.\n%..\n...\n", [
            "carrega mapa.txt", "compra p ab b", "compra p ba d",
            "compra s bb d", "avanca 4", "lposicao bb", "grava fila",
            "compra l bc d", "avanca 4", "estado", "avanca 4", "estado",
            "recupera fila", "lposicao bb",
        ])
        ordem = "2 item(ns) | perda por instante: 0% | Silicio bruto (s, 3 creditos) | Minerio de ferro (f, 2 creditos)"
        self.assertEqual(out.count(ordem), 2)
        self.assertIn("Minerio de ferro: 0\n  Silicio bruto: 1", out)
        self.assertIn("Minerio de ferro: 1\n  Silicio bruto: 1", out)
        self.assertNotIn("Erro:", out)

    def test_fila_cheia_simetrica_em_todas_as_direcoes(self):
        cenarios = (
            ("1 5\n%....\n", "aa", "ab", "ac", "ad", "ae", "d"),
            ("1 5\n....%\n", "ae", "ad", "ac", "ab", "aa", "e"),
            ("5 1\n%\n.\n.\n.\n.\n", "aa", "ba", "ca", "da", "ea", "b"),
            ("5 1\n.\n.\n.\n.\n%\n", "ea", "da", "ca", "ba", "aa", "c"),
        )
        for mapa, p0, t1, t2, t3, t4, direcao in cenarios:
            with self.subTest(direcao=direcao):
                out = simula(mapa, [
                    "carrega mapa.txt",
                    f"compra p {p0} {direcao}",
                    f"compra t {t1} {direcao}",
                    f"compra t {t2} {direcao}",
                    f"compra t {t3} {direcao}",
                    "avanca 10",
                    f"compra t {t4} {direcao}",
                    "avanca",
                    "estado",
                ])
                ultimo_estado = out.rsplit("Instante: 11\nCreditos:", 1)[-1]
                self.assertIn(f"{t1}: Transportador | direcao: {direcao} | vazio", ultimo_estado)
                self.assertIn(f"{t2}: Transportador | direcao: {direcao} | Minerio de ferro", ultimo_estado)
                self.assertIn(f"{t3}: Transportador | direcao: {direcao} | Minerio de ferro", ultimo_estado)
                self.assertIn(f"{t4}: Transportador | direcao: {direcao} | Minerio de ferro", ultimo_estado)
                self.assertNotIn("Bloqueada", ultimo_estado)


@unittest.skipUnless(PERFIL == "perdas", "perfil perdas")
class TestesPerdas(unittest.TestCase):
    def test_silo_e_lancador_perdem_itens(self):
        out = simula("2 2\n%.\n%.\n", [
            "carrega mapa.txt", "compra p aa d", "compra l ab d",
            "compra p ba d", "compra s bb d", "avanca 5", "estado",
            "avanca 5", "estado",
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


@unittest.skipUnless(PERFIL == "configuracao", "perfil configuracao")
class TestesConfiguracao(unittest.TestCase):
    def test_capacidades_periodo_e_valor_alterados(self):
        out = simula("1 3\n%..\n", [
            "carrega mapa.txt", "compra p aa d", "avanca 6", "lposicao aa",
            "compra t ab d", "avanca 2", "lposicao ab",
            "compra l ac d", "avanca 6", "estado",
        ])
        self.assertIn("Minerio de ferro (f, 11 creditos) | Minerio de ferro (f, 11 creditos)", out)
        self.assertIn("progresso: 2/2", out)
        self.assertIn("Minerio de ferro: 3", out)
        self.assertIn("Creditos: 1848\nMaquinas: 3", out)
        self.assertNotIn("Erro:", out)

    def test_receita_duracao_e_quantidade_de_kits_alteradas(self):
        out = simula("5 5\n..$..\n.....\n%....\n.....\n..~..\n", [
            "carrega mapa.txt", "compra p ca d", "compra r cb d",
            "compra p ac b", "compra r bc b", "compra p ec c",
            "compra r dc c", "compra o cc d", "compra l cd d",
            "avanca 9", "lposicao cc", "avanca 4", "estado",
        ])
        self.assertIn("kits prontos: 2", out)
        self.assertIn("Placa de ferro: 0/1", out)
        self.assertIn("duracao: 3", out)
        self.assertIn("Kit de habitat: 2", out)
        self.assertNotIn("Erro:", out)

    def test_salario_e_reducao_de_duracao_alterados(self):
        out = simula("1 2\n%.\n", [
            "carrega mapa.txt", "compra p aa d", "contrata ana",
            "atribui 1 aa", "avanca", "lposicao aa", "estado",
        ])
        self.assertIn("progresso: 0/1", out)
        self.assertIn("Creditos: 1847\nMaquinas: 1", out)
        self.assertIn("Salarios: -3 creditos", out)
        self.assertNotIn("Erro:", out)


if __name__ == "__main__":
    unittest.main(verbosity=2)
