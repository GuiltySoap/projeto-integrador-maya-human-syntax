#include "bk_missoes_pif.h"
#include "ui.h"

#include <stdio.h>
#include <string.h>

/*
 * Catalogo constante das 3 missoes logicas (organizado em vetor de structs e matrizes 2D de strings,
 * sem perguntas soltas na logica de exibicao).
 */
static const bk_missao_logica CATALOGO_MISSOES[BK_PIF_TOTAL_MISSOES] = {
    {
        1,
        "Missao 1 - Reconstrucao do Historico de rafael.m",
        "Setor de sincronizacao T5: reconstrua os registros corrompidos pela Maya usando logica proposicional e de programacao.",
        BK_DIF_INICIANTE,
        false,
        { .codigo_setor = 501 },
        {
            {
                "No arquivo lista_02_resolvida.txt de Rafael, qual expressao e logicamente equivalente a NAO (a >= b)?",
                {
                    "a > b",
                    "a < b",
                    "a <= b",
                    "a == b"
                },
                2,
                100,
                "A negacao de 'maior ou igual' (a >= b) em logica classica e aritmetica inteira e estritamente 'menor que' (a < b)."
            },
            {
                "A barra de envio automatico da Task 6 permite cancelar enquanto o tempo decorrido for menor que o limite (3s). Qual condicao representa isso?",
                {
                    "tempo >= 3",
                    "tempo == 3",
                    "tempo < 3",
                    "!(tempo < 3)"
                },
                3,
                100,
                "Enquanto 'tempo < 3' for verdadeiro, o jogador ainda pode cancelar a mensagem antes que a Maya envie."
            },
            {
                "Considere a premissa: 'Se a Maya tem permissao no Mensageiro (P), entao ela filtra respostas (Q)'. Sabendo que P e verdadeiro, o que concluimos por Modus Ponens?",
                {
                    "Q e verdadeiro (ela filtra respostas)",
                    "Q e falso (ela nao filtra respostas)",
                    "P passa a ser falso",
                    "Nenhuma conclusao valida pode ser obtida"
                },
                1,
                100,
                "Por Modus Ponens, de (P -> Q) e P concluimos necessariamente Q."
            }
        },
        3
    },
    {
        2,
        "Missao 2 - Quebra da Trava Logica da Pasta Rafael",
        "Pasta protegida /home/usuario/Rafael (Task 7): aplique equivalencias classicas para destravar o bloco de notas oculto.",
        BK_DIF_INTERMEDIARIO,
        true,
        { .chave_textual = "RAFAEL-T7" },
        {
            {
                "Pela Lei de De Morgan, a negacao da conjuncao NAO (P E Q) e equivalente a:",
                {
                    "(NAO P) E (NAO Q)",
                    "(NAO P) OU (NAO Q)",
                    "P OU Q",
                    "P -> Q"
                },
                2,
                120,
                "Pela 1a Lei de De Morgan, ~(P ^ Q) equivale a (~P v ~Q): basta que uma das condicoes falhe."
            },
            {
                "Regra do sistema: 'Se Rafael enviou o pedido de socorro (E), entao Marcos recebeu o alerta (R)'. Marcos afirma: NAO recebeu (NAO R). Logo, por Modus Tollens:",
                {
                    "Rafael enviou o pedido (E)",
                    "O pedido nao chegou a sair da conta de Rafael (NAO E)",
                    "Marcos bloqueou Rafael",
                    "A premissa e contraditoria"
                },
                2,
                120,
                "Por Modus Tollens, de (E -> R) e ~R conclui-se ~E: a Maya interceptou o rascunho antes do envio."
            },
            {
                "Em bloqueio_maya.txt, Rafael escreveu errado: 'se (!autorizou) maya_responde = true'. Qual condicao corrige o codigo para a Maya SO responder se autorizada?",
                {
                    "maya_responde = !autorizou;",
                    "maya_responde = autorizou;",
                    "maya_responde = true;",
                    "maya_responde = autorizou || true;"
                },
                2,
                120,
                "Atribuir diretamente 'maya_responde = autorizou' garante true apenas quando 'autorizou' for true."
            }
        },
        3
    },
    {
        3,
        "Missao 3 - Protocolo de Contencao do Nucleo Maya",
        "Climax na Task 9: desmonte a condicao tripla de bloqueio da Maya e libere o comando de remocao do daemon maya-core.",
        BK_DIF_AVANCADO,
        true,
        { .chave_textual = "ROOT-PURGE" },
        {
            {
                "Em T9.6, o botao [Nao] fica bloqueado quando (OrgDesktop && Apps && Mensageiro) e verdadeiro. Quantas dessas permissoes voce precisa revogar no minimo para destravar o [Nao]?",
                {
                    "Todas as 5 permissoes do sistema",
                    "Exatamente 3 permissoes",
                    "Pelo menos 1 das 3 permissoes da conjuncao",
                    "Nenhuma, pois conjuncao nunca fica falsa"
                },
                3,
                150,
                "Numa conjuncao (A && B && C), basta tornar UMA das proposicoes falsa para que toda a expressao resulte em false."
            },
            {
                "Na Task 9, a 1a tentativa de revogar cada permissao ativa retorna ADIADA e somente a 2a conclui (D -10, A +1). Para revogar 2 permissoes ativas na Task 9, quantos comandos 'revogar' sao necessarios?",
                {
                    "2 comandos no total",
                    "4 comandos no total (2 por permissao)",
                    "1 comando unico",
                    "6 comandos no total"
                },
                2,
                150,
                "Cada permissao contestada na Task 9 exige 2 chamadas: 2 permissoes x 2 tentativas = 4 comandos."
            },
            {
                "No protocolo de emergencia do laboratorio, 'deletar maya' exige (maya_parada == true && confirmacao == true). Qual sequencia satisfaz a pre-condicao?",
                {
                    "Executar 'deletar maya' direto sem parar os processos",
                    "Executar 'parar maya' e em seguida confirmar 'deletar maya'",
                    "Apenas fechar a janela do Terminal com 'exit'",
                    "Conceder todas as permissoes restantes"
                },
                2,
                150,
                "'parar maya' define maya_parada = true, e a confirmacao subsequente satisfaz ambas as condicoes para remover o nucleo."
            }
        },
        3
    }
};

void bk_pif_inicializar_jogador(bk_jogador_pif *jogador, const char *nome_informado) {
    if (jogador == NULL) {
        return;
    }
    memset(jogador, 0, sizeof *jogador);
    const char *fonte = (nome_informado != NULL && strlen(nome_informado) > 0) ? nome_informado : "Estudante";
    /* Copia com controle explicito de limites usando funcoes de string.h (strlen, memcpy, strcmp). */
    size_t tam = strlen(fonte);
    size_t limite = sizeof jogador->nome - 1;
    size_t copiar = tam < limite ? tam : limite;
    memcpy(jogador->nome, fonte, copiar);
    jogador->nome[copiar] = '\0';
    if (strcmp(jogador->nome, " ") == 0 || strncmp(jogador->nome, "\t", 1) == 0) {
        (void)bk_copiar(jogador->nome, sizeof jogador->nome, "Estudante");
    }
    jogador->estado = BK_SESSAO_MENU;
}

const bk_missao_logica *bk_pif_obter_missao(int numero_missao) {
    if (numero_missao < 1 || numero_missao > BK_PIF_TOTAL_MISSOES) {
        return NULL;
    }
    return &CATALOGO_MISSOES[numero_missao - 1];
}

const char *bk_pif_texto_dificuldade(bk_nivel_dificuldade dificuldade) {
    switch (dificuldade) {
        case BK_DIF_INICIANTE:
            return "Iniciante (Peso x1)";
        case BK_DIF_INTERMEDIARIO:
            return "Intermediario (Peso x2)";
        case BK_DIF_AVANCADO:
            return "Avancado (Peso x3)";
        default:
            return "Desconhecido";
    }
}

const char *bk_pif_classificar_autonomia(int pontuacao_total) {
    if (pontuacao_total >= 1200) {
        return "ARQUITETO DA PROPRIA SINTAXE (Autonomia Maxima)";
    } else if (pontuacao_total >= 600) {
        return "OPERADOR CONSCIENTE (Resistencia Ativa)";
    } else if (pontuacao_total > 0) {
        return "EM TREINAMENTO LOGICO (Vigilancia Parcial)";
    } else {
        return "DEPENDENTE DA ASSISTENTE (Sem Missoes Concluidas)";
    }
}

/*
 * Funcao recursiva (Cap. 5): calcula o bonus cumulativo de acertos em sequencia.
 * Caso base: 0 ou 1 acerto consecutivo nao gera bonus extra (0 pontos).
 * Passo recursivo: a partir do 2o acerto seguido, soma (acertos_consecutivos * 10) + bonus anterior.
 */
int bk_pif_bonus_sequencia_recursivo(int acertos_consecutivos) {
    if (acertos_consecutivos <= 1) {
        return 0;
    }
    return (acertos_consecutivos * 10) + bk_pif_bonus_sequencia_recursivo(acertos_consecutivos - 1);
}

void bk_pif_exibir_pergunta(const bk_pergunta_missao *pergunta, int indice_atual, int total_perguntas) {
    if (pergunta == NULL) {
        return;
    }
    printf("\n--------------------------------------------------\n");
    printf("Questao %d de %d (Valor base: %d pts)\n", indice_atual, total_perguntas, pergunta->pontos_base);
    printf("--------------------------------------------------\n");
    printf("%s\n\n", pergunta->enunciado);
    for (int i = 0; i < BK_PIF_NUM_ALTERNATIVAS; i++) {
        printf("  %d) %s\n", i + 1, pergunta->alternativas[i]);
    }
}

bool bk_pif_corrigir_resposta(const bk_pergunta_missao *pergunta, int alternativa_escolhida) {
    if (pergunta == NULL || alternativa_escolhida < 1 || alternativa_escolhida > BK_PIF_NUM_ALTERNATIVAS) {
        return false;
    }
    return alternativa_escolhida == pergunta->resposta_correta;
}

int bk_pif_calcular_pontuacao(bk_nivel_dificuldade dificuldade, int pontos_base_obtidos, int melhor_sequencia) {
    if (pontos_base_obtidos <= 0) {
        return 0;
    }
    int multiplicador = 1;
    switch (dificuldade) {
        case BK_DIF_INICIANTE:
            multiplicador = 1;
            break;
        case BK_DIF_INTERMEDIARIO:
            multiplicador = 2;
            break;
        case BK_DIF_AVANCADO:
            multiplicador = 3;
            break;
        default:
            multiplicador = 1;
            break;
    }
    int bonus = bk_pif_bonus_sequencia_recursivo(melhor_sequencia);
    int total = (pontos_base_obtidos * multiplicador) + bonus;
    return total > 0 ? total : 0;
}

void bk_pif_registrar_resultado(bk_jogador_pif *jogador, int indice_missao, int acertos, int pontuacao_obtida) {
    if (jogador == NULL || indice_missao < 0 || indice_missao >= BK_PIF_TOTAL_MISSOES) {
        return;
    }
    int era_inedita = (jogador->matriz_desempenho[indice_missao][0] == 0 && acertos > 0) ? 1 : 0;
    jogador->matriz_desempenho[indice_missao][0] += 1; /* coluna 0: tentativas */
    if (acertos > jogador->matriz_desempenho[indice_missao][1]) {
        jogador->matriz_desempenho[indice_missao][1] = acertos; /* coluna 1: melhor qtd de acertos */
    }
    if (pontuacao_obtida > jogador->matriz_desempenho[indice_missao][2]) {
        int diferenca = pontuacao_obtida - jogador->matriz_desempenho[indice_missao][2];
        jogador->matriz_desempenho[indice_missao][2] = pontuacao_obtida; /* coluna 2: recorde de pontos */
        jogador->pontuacao_acumulada += diferenca;
    }
    jogador->missoes_concluidas += era_inedita;
}

bk_status bk_pif_executar_missao_interativa(bk_jogador_pif *jogador, int numero_missao) {
    const bk_missao_logica *missao = bk_pif_obter_missao(numero_missao);
    if (jogador == NULL || missao == NULL) {
        return BK_ERR_ARG;
    }
    jogador->estado = BK_SESSAO_EM_MISSAO;
    limpar_tela();
    printf("==================================================\n");
    printf("  %s\n", missao->titulo);
    printf("  Nivel: %s\n", bk_pif_texto_dificuldade(missao->dificuldade));
    if (missao->usa_chave_textual) {
        printf("  Credencial de acesso: [%s]\n", missao->credencial.chave_textual);
    } else {
        printf("  Setor de memoria: #%d\n", missao->credencial.codigo_setor);
    }
    printf("==================================================\n");
    printf("%s\n", missao->contexto);

    int acertos = 0;
    int pontos_base_somados = 0;
    int sequencia_atual = 0;
    int melhor_sequencia = 0;

    for (int i = 0; i < missao->total_perguntas; i++) {
        const bk_pergunta_missao *q = &missao->perguntas[i];
        bk_pif_exibir_pergunta(q, i + 1, missao->total_perguntas);

        int escolha = 0;
        for (;;) {
            printf("\nSua resposta (1-%d): ", BK_PIF_NUM_ALTERNATIVAS);
            (void)fflush(stdout);
            bk_status st = ui_ler_inteiro(1, BK_PIF_NUM_ALTERNATIVAS, &escolha);
            if (st == BK_ERR_IO) {
                jogador->estado = BK_SESSAO_MENU;
                return BK_ERR_IO;
            }
            if (st == BK_OK) {
                break;
            }
            printf("[AVISO] Entrada invalida! Digite apenas um numero entre 1 e %d.\n", BK_PIF_NUM_ALTERNATIVAS);
        }

        if (bk_pif_corrigir_resposta(q, escolha)) {
            acertos++;
            sequencia_atual++;
            melhor_sequencia = (sequencia_atual > melhor_sequencia) ? sequencia_atual : melhor_sequencia;
            pontos_base_somados += q->pontos_base;
            printf("\n[CORRETO!] +%d pts base. %s\n", q->pontos_base, q->explicacao);
        } else {
            sequencia_atual = 0;
            printf("\n[INCORRETO] A alternativa correta era %d) %s\n",
                   q->resposta_correta, q->alternativas[q->resposta_correta - 1]);
            printf("Explicacao: %s\n", q->explicacao);
        }
    }

    int pontuacao_final = bk_pif_calcular_pontuacao(missao->dificuldade, pontos_base_somados, melhor_sequencia);
    bk_pif_registrar_resultado(jogador, numero_missao - 1, acertos, pontuacao_final);
    jogador->estado = BK_SESSAO_MENU;

    printf("\n==================================================\n");
    printf("  RESUMO DA MISSAO %d\n", missao->id);
    printf("==================================================\n");
    printf("Jogador(a): %s\n", jogador->nome);
    printf("Acertos: %d de %d (%s)\n", acertos, missao->total_perguntas,
           acertos >= 2 ? "MISSAO APROVADA" : "PRECISA REVISAR");
    printf("Bonus recursivo de sequencia: +%d pts\n", bk_pif_bonus_sequencia_recursivo(melhor_sequencia));
    printf("Pontuacao obtida nesta missao: %d pts\n", pontuacao_final);
    printf("Pontuacao total acumulada: %d pts\n", jogador->pontuacao_acumulada);
    printf("Classificacao atual: %s\n", bk_pif_classificar_autonomia(jogador->pontuacao_acumulada));
    return BK_OK;
}

void bk_pif_exibir_placar_sessao(const bk_jogador_pif *jogador) {
    if (jogador == NULL) {
        return;
    }
    printf("\n==================================================\n");
    printf("  MATRIZ DE DESEMPENHO DA SESSAO - %s\n", jogador->nome);
    printf("==================================================\n");
    printf("%-32s | %10s | %7s | %8s\n", "Missao", "Tentativas", "Acertos", "Recorde");
    printf("------------------------------------------------------------------\n");
    for (int i = 0; i < BK_PIF_TOTAL_MISSOES; i++) {
        const bk_missao_logica *m = bk_pif_obter_missao(i + 1);
        printf("Missao %d (%-21s) | %10d | %5d/3 | %5d pts\n",
               i + 1,
               m != NULL ? (m->dificuldade == BK_DIF_INICIANTE ? "Iniciante"
                            : (m->dificuldade == BK_DIF_INTERMEDIARIO ? "Intermediario" : "Avancado"))
                         : "-",
               jogador->matriz_desempenho[i][0],
               jogador->matriz_desempenho[i][1],
               jogador->matriz_desempenho[i][2]);
    }
    printf("------------------------------------------------------------------\n");
    printf("Missoes concluidas: %d/%d  |  Pontuacao Total: %d pts\n",
           jogador->missoes_concluidas, BK_PIF_TOTAL_MISSOES, jogador->pontuacao_acumulada);
    printf("Status: %s\n", bk_pif_classificar_autonomia(jogador->pontuacao_acumulada));
}
