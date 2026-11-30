/*
 * Backend e Jogo de Terminal em C (Maya: Human Syntax - HumaxOS v2.1).
 *   - Sem argumentos: abre o modo interativo completo no terminal (menu principal com switch-case,
 *     3 missoes logicas estruturadas da Unidade 2 de PIF, campanha completa T1..T9 + AV e placar).
 *   - `--choice <id>` / `--v21-choice <id>`: modo CLI de contrato JSON compartilhado com o Godot.
 */
#include "bk_args.h"
#include "bk_comando.h"
#include "bk_maya_v21.h"
#include "bk_missoes_pif.h"
#include "game.h"
#include "json_loader.h"
#include "ui.h"

#include <stdio.h>
#include <string.h>

#define BK_VERSAO "2.1.0"
#define BK_ROTEIRO_PADRAO "dialogues.json"

/* Prototipos explicitos declarados antes da main() (Cap. 5). */
static void mostrar_ajuda(void);
static bool arquivo_acessivel(const char *path);
static void exibir_menu_principal(const bk_jogador_pif *jogador, const char *roteiro);
static bool perguntar_jogar_novamente(void);
static bk_status modo_interativo(const bk_args *args);

int main(int argc, char **argv) {
    bk_cjson_instalar_hooks();
    bk_args args;
    char err[BK_ERR_MSG_MAX];
    bk_status st = bk_args_interpretar(argc, argv, &args, err, sizeof err);
    if (st != BK_OK) {
        fprintf(stderr, "[ERRO] %s\nUse --help para ver as opcoes.\n", err);
        return (int)st;
    }
    if (args.ajuda) {
        mostrar_ajuda();
        return 0;
    }
    if (args.versao) {
        puts("maya_backend " BK_VERSAO);
        return 0;
    }
    if (args.tem_escolha) {
        bk_estado estado;
        char usado[BK_PATH_MAX];
        st = bk_comando_escolha(&args, &estado, usado, sizeof usado, err, sizeof err);
        if (st != BK_OK) {
            fprintf(stderr, "[ERRO] %s (%s)\n", err, bk_status_str(st));
            return (int)st;
        }
        printf("ok: escolha '%s' aplicada; estado gravado em %s\n", estado.choice_id, usado);
        return 0;
    }
    if (args.tem_escolha_v21) {
        bk_maya_estado estado_v21;
        char usado[BK_PATH_MAX];
        st = bk_maya_executar_comando_v21(&args, &estado_v21, usado, sizeof usado, err, sizeof err);
        if (st != BK_OK) {
            fprintf(stderr, "[ERRO] %s (%s)\n", err, bk_status_str(st));
            return (int)st;
        }
        printf("ok: escolha v2.1 '%s' aplicada (D=%d, A=%d, final=%s); estado gravado em %s\n",
               estado_v21.choice_id, estado_v21.dependencia_maya, estado_v21.autonomia_jogador,
               bk_maya_final_id(estado_v21.final_obtido), usado);
        return 0;
    }
    st = modo_interativo(&args);
    return (int)st;
}

static void mostrar_ajuda(void) {
    puts("Uso: maya_backend [opcoes]\n"
         "  --choice <id>          aplica a escolha <id> do catalogo legado (schema_version 1) e grava estado_jogo.json\n"
         "  --v21-choice <id>      aplica a escolha <id> do Roteiro v2.1 (schema_version 2) e grava estado_jogo.json\n"
         "  --nome <nome>          nome do jogador para inferencia de genero {o/a} no modo --v21-choice\n"
         "  --out <caminho>        arquivo de estado (padrao: $MAYA_USER_DIR/estado_jogo.json ou ./estado_jogo.json)\n"
         "  --catalog <caminho>    catalogo de escolhas (padrao: choices.json)\n"
         "  --timestamp <iso>      carimbo fixo YYYY-MM-DDTHH:MM:SSZ (testes)\n"
         "  --reset                ignora o estado gravado e parte dos valores iniciais\n"
         "  --dialogues <caminho>  roteiro do modo interativo (padrao: dialogues.json)\n"
         "  --help, -h             esta ajuda\n"
         "  --version              versao\n"
         "Sem --choice abre o modo interativo no terminal (missoes logicas + campanha completa).\n"
         "Codigos de saida: 0 ok, 2 argumento, 3 formato do id, 4 id desconhecido, 5 E/S, 6 json, 7 memoria, 8 esquema, 9 limite.");
}

static bool arquivo_acessivel(const char *path) {
    if (path == NULL) {
        return false;
    }
    FILE *f = fopen(path, "rb");
    if (f != NULL) {
        fclose(f);
        return true;
    }
    return false;
}

static void exibir_menu_principal(const bk_jogador_pif *jogador, const char *roteiro) {
    printf("==================================================\n");
    printf("         MAYA HUMAN SYNTAX - HUMAXOS v2.1         \n");
    printf("==================================================\n");
    printf("Operador(a): %s | Pontos: %d | Missoes: %d/%d\n\n",
           jogador->nome, jogador->pontuacao_acumulada,
           jogador->missoes_concluidas, BK_PIF_TOTAL_MISSOES);
    printf("1. Missao 1 - Reconstrucao do Historico (Iniciante)\n");
    printf("2. Missao 2 - Trava Logica da Pasta Rafael (Intermediario)\n");
    printf("3. Missao 3 - Protocolo de Contencao da Maya (Avancado)\n");
    printf("4. Campanha Narrativa Completa (Roteiro v2.1 - Tasks 1 a 9 + AV)\n");
    printf("5. Demonstracao por Roteiro JSON (%s)\n", roteiro);
    printf("6. Ver Placar e Matriz de Desempenho\n");
    printf("0. Sair\n");
    printf("\nEscolha uma opcao (0-6): ");
    (void)fflush(stdout);
}

static bool perguntar_jogar_novamente(void) {
    for (;;) {
        printf("\nDeseja jogar novamente / voltar ao menu principal? (S/N): ");
        (void)fflush(stdout);
        char resposta[16];
        if (!ui_ler_linha(resposta, sizeof resposta)) {
            return false;
        }
        if (resposta[0] == 'S' || resposta[0] == 's') {
            return true;
        }
        if (resposta[0] == 'N' || resposta[0] == 'n') {
            return false;
        }
        printf("[AVISO] Resposta invalida! Digite S para continuar ou N para encerrar.\n");
    }
}

static bk_status modo_interativo(const bk_args *args) {
    const char *roteiro = args->tem_dialogos ? args->dialogos :
        (arquivo_acessivel("maya_dialogue.json") ? "maya_dialogue.json" :
         (arquivo_acessivel("backend/maya_dialogue.json") ? "backend/maya_dialogue.json" : BK_ROTEIRO_PADRAO));
    char err[BK_ERR_MSG_MAX];
    bk_jogador_pif jogador;

    limpar_tela();
    printf("==================================================\n");
    printf("    INICIALIZANDO TERMINAL HUMAXOS - SESSAO PIF   \n");
    printf("==================================================\n");
    char nome_inicial[BK_PIF_NOME_MAX];
    if (args->tem_nome) {
        bk_pif_inicializar_jogador(&jogador, args->nome);
    } else {
        printf("Identifique-se (digite seu nome ou pressione ENTER): ");
        (void)fflush(stdout);
        if (!ui_ler_linha(nome_inicial, sizeof nome_inicial)) {
            return BK_OK;
        }
        bk_pif_inicializar_jogador(&jogador, nome_inicial);
    }

    bool aviso_menu_invalido = false;
    while (jogador.estado != BK_SESSAO_ENCERRADA) {
        limpar_tela();
        if (aviso_menu_invalido) {
            printf("[AVISO] Opcao invalida! Digite apenas um numero inteiro entre 0 e 6.\n\n");
            aviso_menu_invalido = false;
        }
        exibir_menu_principal(&jogador, roteiro);

        int opcao = -1;
        bk_status st = ui_ler_inteiro(0, 6, &opcao);
        if (st == BK_ERR_IO) {
            return BK_OK;
        }
        if (st != BK_OK) {
            aviso_menu_invalido = true;
            continue;
        }

        /* Menu principal estruturado com switch-case (Cap. 4). */
        switch (opcao) {
            case 1:
            case 2:
            case 3:
                st = bk_pif_executar_missao_interativa(&jogador, opcao);
                if (st == BK_ERR_IO) {
                    return BK_OK;
                }
                break;

            case 4: {
                bk_maya_estado v21;
                bk_maya_estado_inicial(&v21, jogador.nome);
                printf("\nAtivar tempo estendido de acessibilidade na barra da Task 6 (6.0s em vez de 3.0s)? (S/N): ");
                (void)fflush(stdout);
                char acc[8];
                if (ui_ler_linha(acc, sizeof acc) && (acc[0] == 'S' || acc[0] == 's')) {
                    v21.tempo_estendido = true;
                }
                const char *saida_v21 = args->tem_saida ? args->saida : "estado_maya_v21.json";
                st = bk_maya_jogar_v21(&v21, saida_v21, err, sizeof err);
                if (st != BK_OK) {
                    fprintf(stderr, "[ERRO] %s\n", err);
                    return st;
                }
                break;
            }

            case 5: {
                GameState jogo;
                memset(&jogo, 0, sizeof jogo);
                jogo.autonomia = 100;
                st = executar_jogo(roteiro, &jogo, err, sizeof err);
                if (st != BK_OK) {
                    fprintf(stderr, "[ERRO] %s\n", err);
                    return st;
                }
                limpar_tela();
                printf("==================================================\n");
                printf("            FIM DA DEMONSTRACAO DO JOGO           \n");
                printf("==================================================\n\n");
                printf("Autonomia Final do Utilizador: %d%%\n", jogo.autonomia);
                printf("Status do Perfil: %s\n\n",
                       jogo.autonomia <= 40 ? "ALOCADO COMO ATIVO/PRODUTO" : "DESCONECTADO COM SUCESSO");
                break;
            }

            case 6:
                limpar_tela();
                bk_pif_exibir_placar_sessao(&jogador);
                (void)esperar_enter();
                continue;

            case 0:
                jogador.estado = BK_SESSAO_ENCERRADA;
                printf("\nEncerrando a sessao do HumaxOS... Ate logo, %s!\n", jogador.nome);
                return BK_OK;

            default:
                aviso_menu_invalido = true;
                continue;
        }

        if (!perguntar_jogar_novamente()) {
            jogador.estado = BK_SESSAO_ENCERRADA;
            bk_pif_exibir_placar_sessao(&jogador);
            printf("\nObrigado por jogar Maya: Human Syntax!\n");
            return BK_OK;
        }
    }
    return BK_OK;
}
