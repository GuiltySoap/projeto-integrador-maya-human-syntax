#ifndef BK_MISSOES_PIF_H
#define BK_MISSOES_PIF_H
/*
 * Modulo de Missoes Logicas do Terminal (PIF - Unidade 2, Cap. 4, 5, 7, 8 e 9).
 *
 * Reune tres missoes jogaveis do inicio ao fim ambientadas no universo de Maya: Human Syntax:
 *   - Missao 1 (Iniciante):     Reconstrucao Logica do Historico (Task 5)
 *   - Missao 2 (Intermediario): Desbloqueio da Trava Logica de Rafael (Task 7)
 *   - Missao 3 (Avancado):      Protocolo de Contencao do Nucleo Maya (Task 9)
 *
 * Todos os dados (enunciados, matriz 2D de alternativas, gabaritos e pontuacoes)
 * vivem em estruturas tipadas (typedef struct / enum / union) e vetores constantes,
 * manipulados por ponteiros com verificacao estrita de limites.
 */
#include "bk_common.h"

#include <stdbool.h>
#include <stddef.h>

#define BK_PIF_TOTAL_MISSOES 3
#define BK_PIF_PERGUNTAS_POR_MISSAO 3
#define BK_PIF_NUM_ALTERNATIVAS 4
#define BK_PIF_COLUNAS_MATRIZ 3 /* [0]=tentativas, [1]=acertos_melhor, [2]=maior_pontuacao */

#define BK_PIF_NOME_MAX 64
#define BK_PIF_TITULO_MAX 96
#define BK_PIF_CONTEXTO_MAX 256
#define BK_PIF_ENUNCIADO_MAX 320
#define BK_PIF_ALTERNATIVA_MAX 128
#define BK_PIF_EXPLICACAO_MAX 220
#define BK_PIF_CHAVE_MAX 16

/* Enum do nivel de dificuldade da missao (Cap. 8). */
typedef enum {
    BK_DIF_INICIANTE = 1,
    BK_DIF_INTERMEDIARIO = 2,
    BK_DIF_AVANCADO = 3
} bk_nivel_dificuldade;

/* Enum do estado atual da sessao do jogador no terminal (Cap. 8). */
typedef enum {
    BK_SESSAO_MENU = 0,
    BK_SESSAO_EM_MISSAO = 1,
    BK_SESSAO_ENCERRADA = 2
} bk_estado_sessao_pif;

/* Union para representar o identificador de desbloqueio da missao: codigo numerico ou chave textual (Cap. 8). */
typedef union {
    int codigo_setor;
    char chave_textual[BK_PIF_CHAVE_MAX];
} bk_credencial_missao;

/* Estrutura de uma questao logica com matriz 2D de alternativas (Cap. 7 e Cap. 8). */
typedef struct {
    char enunciado[BK_PIF_ENUNCIADO_MAX];
    char alternativas[BK_PIF_NUM_ALTERNATIVAS][BK_PIF_ALTERNATIVA_MAX];
    int resposta_correta; /* 1 a BK_PIF_NUM_ALTERNATIVAS */
    int pontos_base;
    char explicacao[BK_PIF_EXPLICACAO_MAX];
} bk_pergunta_missao;

/* Estrutura de uma missao completa com vetor de perguntas (Cap. 7 e Cap. 8). */
typedef struct {
    int id;
    char titulo[BK_PIF_TITULO_MAX];
    char contexto[BK_PIF_CONTEXTO_MAX];
    bk_nivel_dificuldade dificuldade;
    bool usa_chave_textual;
    bk_credencial_missao credencial;
    bk_pergunta_missao perguntas[BK_PIF_PERGUNTAS_POR_MISSAO];
    int total_perguntas;
} bk_missao_logica;

/* Estrutura do perfil do jogador na sessao, com matriz 2D de desempenho por missao (Cap. 7, 8 e 9). */
typedef struct {
    char nome[BK_PIF_NOME_MAX];
    int pontuacao_acumulada;
    int missoes_concluidas;
    bk_estado_sessao_pif estado;
    int matriz_desempenho[BK_PIF_TOTAL_MISSOES][BK_PIF_COLUNAS_MATRIZ];
} bk_jogador_pif;

/* Prototipos das funcoes do modulo de missoes (Cap. 5). */
void bk_pif_inicializar_jogador(bk_jogador_pif *jogador, const char *nome_informado);
const bk_missao_logica *bk_pif_obter_missao(int numero_missao);
const char *bk_pif_texto_dificuldade(bk_nivel_dificuldade dificuldade);
const char *bk_pif_classificar_autonomia(int pontuacao_total);
int bk_pif_bonus_sequencia_recursivo(int acertos_consecutivos);
void bk_pif_exibir_pergunta(const bk_pergunta_missao *pergunta, int indice_atual, int total_perguntas);
bool bk_pif_corrigir_resposta(const bk_pergunta_missao *pergunta, int alternativa_escolhida);
int bk_pif_calcular_pontuacao(bk_nivel_dificuldade dificuldade, int pontos_base_obtidos, int melhor_sequencia);
void bk_pif_registrar_resultado(bk_jogador_pif *jogador, int indice_missao, int acertos, int pontuacao_obtida);
bk_status bk_pif_executar_missao_interativa(bk_jogador_pif *jogador, int numero_missao);
void bk_pif_exibir_placar_sessao(const bk_jogador_pif *jogador);

#endif
