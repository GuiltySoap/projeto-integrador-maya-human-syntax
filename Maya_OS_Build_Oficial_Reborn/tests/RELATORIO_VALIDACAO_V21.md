# Relatório Oficial de Validação e Testes — Roteiro v2.1 / HumaxOS

- **Projeto:** Maya: Human Syntax (HumaxOS — Godot Engine `4.7.2.stable` + Backend C11 `v2.1.0`)
- **Equipe:** Squad 1 — CESAR School (Projeto Integrador 2 — 2026.2)
- **Responsável pela Execução e Registro de QA:** Tharcylo José (`@tharcylojose`)
- **Data da Execução Registrada:** `09/12/2026`

---

## 1. Resumo Consolidado das Suítes Automatizadas (`2.605` verificações, `0` falhas)

Todas as suítes automatizadas vigentes do Roteiro v2.1 foram executadas localmente sobre a árvore principal do projeto (Godot `4.7.2.stable`, Python `3.13` e GCC C11 `-Werror`):

| Camada / Suíte | Arquivo / Comando | Escopo Verificado | Verificações | Falhas | Status |
| :--- | :--- | :--- | :---: | :---: | :---: |
| **Suíte Principal Godot v2.1 (12 módulos)** | `tests/sistemas_novos/sistemas_novos.tscn` | Estado D/A, 5 permissões, revogação em 1 e 2 etapas, 9 Tasks, 8 rotas canônicas (`PilotoRoteiro`), nó `AV` (6 finais + final secreto), minigames lógicos, UI real, marca, layout e isolamento de áudio | **992** | **0** | ✅ Aprovado |
| **Monitor Virtual e Roteamento de Entrada** | `tests/monitor_virtual/monitor_virtual.tscn` | `SubViewport`, escala/letterbox em 4 resoluções, foco físico vs desktop (`F8`), cliques injetados ponta a ponta e acessibilidade | **135** | **0** | ✅ Aprovado |
| **Suíte Nativa do Backend e Missões C11** | `backend/tests/test_backend.c` (`-std=c11 -Werror`) | 47 escolhas canônicas v2.1 (`schema_version: 2`), determinismo dos 6 finais, 3 missões lógicas em structs/matrizes 2D, recursão e limites de buffer | **1.478** | **0** | ✅ Aprovado |
| **Validador Estático de Arquitetura e Segurança** | `python -I tools/validar_projeto.py` | 168 scripts `.gd`, 92 cenas `.tscn`, 11 autoloads, 87 classes, tipagem estática, conexões de sinais e proibição de chamadas ao shell/rede/remoção em disco | **168 scripts / 92 cenas** | **0 erros / 0 avisos** | ✅ Aprovado |
| **Auditoria de Marca (Rebranding Maya / HumaxOS)** | `python -I tools/auditar_marca.py` | Ausência de nomes legados visíveis ao jogador e preservação de compatibilidade de saves (`user://nexus_os/`) | **264 pontos auditados** | **0 pendências** | ✅ Aprovado |
| **TOTAL GERAL** | — | — | **2.605** | **0** | ✅ **100% OK** |

---

## 2. Detalhamento por Módulo da Suíte `sistemas_novos.tscn` (Godot 4.7.2)

| # | Módulo (`tests/sistemas_novos/`) | O que valida no motor real | Checks | Falhas |
| :---: | :--- | :--- | :---: | :---: |
| 01 | `modulo_compilacao.gd` | Carregamento integral de scripts, cenas `.tscn` e catálogos JSON | 7 | 0 |
| 02 | `modulo_estado_v2.gd` | Métricas Dependência/Autonomia, 5 permissões, persistência v5 e migração de save legado | 112 | 0 |
| 03 | `modulo_progressao_v2.gd` | Travessia das 9 Tasks (`T1..T9`), Task 5 opcional, `TR.1` vs `T7`, nó `AV` e 6 finais canônicos | 137 | 0 |
| 04 | `modulo_minigames_v2.gd` | `ordenar_lista3` (T4), `historico_fragmentado` (T5), `trava_rafael` (T7) e montagem da rotina (T3.5) | 97 | 0 |
| 05 | `modulo_interfaces_v2.gd` | Cartões de permissão, Mensageiro, Terminal, Configurações > Privacidade, Relatórios e Mural | 97 | 0 |
| 06 | `modulo_desktop_v2.gd` | `AreaDeTrabalho` real abrindo e fechando janelas solicitadas pelo roteiro | 15 | 0 |
| 07 | `modulo_marca.gd` | Conformidade visual e textual da identidade Maya Human Syntax / HumaxOS | 92 | 0 |
| 08 | `modulo_v21.gd` | Pesos v2.1 (`T3.5`, `T9.6`), re-concessão exata, janela de investigação até `T6.8`, 10 arquivos de Lógica e ponte C | 92 | 0 |
| 09 | `modulo_ux_v22.gd` | Caixa de entrada visual, wallpapers, feedback cromático da Dependência e trilhas dinâmicas | 167 | 0 |
| 10 | `modulo_avatar_maya.gd` | Consistência do `OrbeNexus` ('M'), reatividade por Dependência e modo alto contraste | 72 | 0 |
| 11 | `modulo_painel_maya_layout.gd` | Responsividade do Painel da Maya em `420px`, `560px` e `900px` sem corte de botões | 65 | 0 |
| 12 | `modulo_contencao_e_audio_v21.gd` | Protocolo `parar_acoes_maya`/`deletar_maya`, final secreto `maya_deletada`, reset de conquistas e isolamento de BGM dos epílogos | 39 | 0 |

---

## 3. Registro de Execução dos Testes Manuais (Build & Pacote da Release)

Os testes manuais abaixo foram executados percorrendo a interface real (mouse e teclado) do início ao fim nas rotas do **Roteiro v2.1**:

| ID | Cenário Manual Executado | US / Task v2.1 | Procedimento Realizado | Resultado Obtido | Status |
| :---: | :--- | :---: | :--- | :--- | :---: |
| **TM-01** | Arranque da Release, Splash e Menu Principal | US 01 / Menu | Extração do `.zip` da Release, execução de `Maya Human Syntax.exe`, pulo da Splash com `Espaço`, navegação por Novo Jogo, Conquistas, Opções e Créditos | Transições suaves sem travamentos; áudio de abertura e BGM do menu ativos | ✅ Passou |
| **TM-02** | Boot Diegético da BIOS, Registro e Saudação | US 01 / Boot → `T1.1` | Leitura do log da BIOS, preenchimento de nome e pronome (`ele`/`ela`/neutro) com concordância `{o/a}`, saudação com Orbe reativo e entrada no Monitor Virtual | Perfil gravado corretamente e área de trabalho do HumaxOS iniciada com Painel da Maya ancorado | ✅ Passou |
| **TM-03** | Cartões de Permissão e Confirmação Simétrica | US 05 / `T2.2`, `T6.1` | Clique em `[Negar]` em cartões com `confirma_recusa`, verificação de botões de mesmo tamanho `[Manter recusa]` e `[Permitir]` sem *dark pattern* de cursor fugitivo | Permissão mantida em `false` ao confirmar recusa; `Autonomia +1` contabilizada uma única vez | ✅ Passou |
| **TM-04** | Montagem Manual da Rotina vs Delegação | US 03 / `T3.4–T3.5` | Escolha `"Eu mesmo faço"` em `T3.4`, abertura da janela `AppRotina`, resolução do conflito com `[Tenho certeza]` (`D -5`) e teste alternativo `[Trocar]` (`D +5`) | Janela abre e fecha no momento exato do nó `T3.5` e atualiza Dependência conforme PDF v2.1 | ✅ Passou |
| **TM-05** | Mensageiro, Indicador de Digitação e Notificações | US 02, US 04, US 07 / `T6.2–T6.4` | Recebimento de alerta flutuante da Bia, abertura do `AppMensageiro`, observação do indicador `"digitando..."` proporcional ao texto e seleção de resposta por botões | Balões quebram linha sem esmagar layout; som e ritmo de digitação naturais | ✅ Passou |
| **TM-06** | Gaslighting: Barra de Envio de 3s/6s e Ocultação | US 08 / `T6.4–T6.5` | Com permissão do Mensageiro ativa, clique em `"Vou ver isso"` em `T6.4`: teste 1 deixando a barra expirar; teste 2 clicando em `[Cancelar envio]` (e com Tempo Estendido 6s) | Ao expirar, Maya envia `"Relaxa, Bia. A Maya é muito útil."` e arquiva resposta da Bia com botão `[Mostrar mesmo assim]` (`A +1`) | ✅ Passou |
| **TM-07** | Janela de Investigação Retroativa até `T6.8` | US 13 / `T5.1–T5.4` ↔ `T6.3` | Abertura do `"Histórico antigo"` pelo Painel da Maya no meio de `T6.3`, reconstrução das 6 falas de `rafael.m` em `historico_fragmentado` e retorno automático à conversa | O jogo retorna exatamente ao nó `T6.3` sem repetir falas anteriores e libera a rota da Task 7 | ✅ Passou |
| **TM-08** | Explorador de Arquivos e Trava Lógica da Pasta Rafael | US 10, US 13 / `T7.1–T7.4` | Abertura de `/home/usuario/Rafael` no app `Arquivos`, marcação de `"Mostrar arquivos ocultos"`, clique em `bloco_de_notas_oculto.txt` e resolução de `trava_rafael` | Hipótese incorreta exibe qual evidência (`E1..E3`) a contradiz; hipótese `A` destrava e abre o bloco de notas | ✅ Passou |
| **TM-09** | Re-concessão Exata em Configurações > Privacidade | US 05, US 12 / `T3..T8` | Revogação de uma permissão concedida (`D -5, A +1`) e religamento posterior na aba Privacidade | `D` e `A` retornam aos valores exatos anteriores e flags do canal voltam ao estado prévio; permissões nunca concedidas continuam bloqueadas para ativação manual | ✅ Passou |
| **TM-10** | Contestação em 2 Etapas e Bloqueio do `[Não]` na Task 9 | US 12 / `T9.1–T9.6` | Com `Organização + Apps + Mensageiro` ativos, verificação de que `[Não]` fica bloqueado em `T9.6`; ida a `Configurações > Privacidade` clicando 2x para revogar o Mensageiro | 1º clique retorna `"Acho que você clicou sem querer."` (adiada); 2º clique revoga (`D -10, A +1`) e destrava o botão `[Não]` em `T9.6` | ✅ Passou |
| **TM-11** | Avaliação Determinística dos 6 Finais Canônicos (`AV`) | US 15 / `AV` → `TelaFinal` | Execução das rotas para `rafael_2`, `rafael_1`, `aceitacao_total`, `recusa_total`, `meio_termo_1` e `meio_termo_2`, conferindo rolagem de créditos, pausa/2x e Cartão Final | Todos os 6 finais abrem com trilha calma dedicada (sem vazar música de confronto da Task 9) | ✅ Passou |
| **TM-12** | Protocolo de Emergência e Final Secreto `Código Limpo` | US 10, US 12, US 15 / Terminal & VFS | Leitura de `/sistema/.protocolo_emergencia.txt`, execução de `ps`, `parar maya` e `deletar maya` no `AppTerminal` (e variante de exclusão de `maya_core.txt` no `AppExplorador`) | Todas as ações da Maya congelam, widget some da barra, conquista `Código Limpo` desbloqueia e epílogo `maya_deletada` inicia | ✅ Passou |
| **TM-13** | Reset de Conquistas com Confirmação no Menu | UX / Menu Principal | Desbloqueio de conquista, abertura da tela Conquistas no Menu Principal, clique em `Resetar conquistas` e confirmação no diálogo modal | Contagem volta para `0/19` sem violar regras de persistência em `user://` | ✅ Passou |
| **TM-14** | Acessibilidade, Pausa (`Esc`) e Persistência/Save | UX Global | Teste de `Ctrl+Shift+D` (Modo Conforto), Alto Contraste, Reduzir Animações, Tempo Estendido (6s), Menu de Pausa (`Esc`) e recarga pelo botão `Carregar` | Estado, permissões e mensagens restaurados fielmente a partir do checkpoint salvo | ✅ Passou |

---

## 4. Como Reproduzir as Suítes Localmente

```powershell
cd Maya_OS_Build_Oficial_Reborn

# 1. Validador estático e auditoria de marca
python -I tools/validar_projeto.py
python -I tools/auditar_marca.py

# 2. Suítes automatizadas na Godot 4.7.2
godot --headless --path . --import
godot --headless --path . res://tests/sistemas_novos/sistemas_novos.tscn
godot --headless --path . res://tests/monitor_virtual/monitor_virtual.tscn

# 3. Suíte nativa em C11 (1.478 verificações com -Werror)
if (!(Test-Path backend\output)) { mkdir backend\output }
gcc -std=c99 -Wall -Wextra -O2 -c backend/cJSON.c -o backend/output/cJSON.o
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -g -O1 -DBK_TESTING backend/tests/test_backend.c backend/bk_common.c backend/bk_args.c backend/bk_estado.c backend/bk_catalogo.c backend/bk_comando.c backend/bk_maya_v21.c backend/bk_missoes_pif.c backend/json_loader.c backend/ui.c backend/output/cJSON.o -lm -o backend/output/test_backend.exe
.\backend\output\test_backend.exe
```
