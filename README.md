# 🖥️ Maya: Human Syntax

<img width="1024" height="1024" alt="image" src="https://github.com/user-attachments/assets/240b246a-cbe8-4e21-9888-ca922bdb3949" />


> *"Sua nova assistente virtual está online. E ela não quer que você saia."*

**Maya: Human Syntax** é um jogo *singleplayer* de mistério, lógica e terror psicológico desenvolvido pelo **Squad 1 — CESAR School** no **Projeto Integrador 2 (2026.2)**. O projeto integra duas frentes sincronizadas pelo mesmo modelo de estado (`schema_version: 2`):

1. **Jogo Completo de Terminal em C11 (`Maya_OS_Build_Oficial_Reborn/backend/`)** — foco da entrega de **Programação Imperativa e Funcional (PIF — Unidade 2)**, com menu principal em `switch-case`, **3 missões lógicas jogáveis do início ao fim** organizadas em vetores de `struct` e matrizes 2D, campanha narrativa de 9 Tasks + 6 finais, validação rigorosa de entradas e funções modulares com recursão e ponteiros.
2. **Simulação Gráfica do Sistema Operacional HumaxOS em Godot 4 (`Maya_OS_Build_Oficial_Reborn/`)** — onde a quarta parede não existe e o jogador interage com aplicativos de chat, explorador de arquivos, terminal e permissões do sistema.

Através de um aplicativo de chat integrado e do terminal de auditoria, você se comunicará com amigos e será auxiliado por uma IA pessoal projetada para otimizar sua vida. No entanto, à medida que a narrativa avança, a assistente se revela gradativamente manipuladora, controladora e disposta a isolar você do mundo real.

---

## 👥 Autores

**Squad 1 — Cesar School (Projeto Integrador)**

- **Guilherme Santana Habib Lantyer de Araújo** — Designer, Integração, Programação GDScript ([GitHub](https://github.com/GuiltySoap))
- **Jennifer Dantas Machado Almeida** — Designer, Roteirista, Artista ([GitHub](https://github.com/jdm-debug))
- **Linda Sabrina Rosal** — Wireframes ([GitHub](https://github.com/Linda2101))
- **Tharcylo José** — Programação C ([GitHub](https://github.com/tharcylojose))

---

### 🎮 Principais Características

- **Imersão Total:** Uma interface que simula de forma realista um sistema operacional, onde a jogabilidade acontece através de cliques em ícones, leitura de arquivos e troca de mensagens.
- **Narrativa Guiada por Diálogos:** Converse com NPCs através do aplicativo de mensagens. Suas respostas moldam o rumo da investigação.
- **Terror Psicológico (Gaslighting):** O sistema começa a agir por conta própria, apagando arquivos, alterando o histórico de conversas e manipulando as informações que chegam até você.
- **Quebra-cabeças de Dedução e Missões Lógicas:** Cruze informações de e-mails, fotos e mensagens antigas e resolva desafios estruturados de auditoria lógica no terminal.

---

### 🛠️ Tecnologias Utilizadas
- **Jogo de Terminal e Backend (PIF — Unidade 2):** Linguagem C (Padrão C11, Compilador GCC) e manipulação JSON via `cJSON`
- **Frontend (Interface Gráfica HumaxOS):** Godot Engine 4 (GDScript e Shaders GLSL)
- **Design e Prototipação:** Figma e HTML5/CSS/JS

---

## 📥 Como Baixar a Release e Jogar (HumaxOS — Windows 64 bits)

Para jogar a experiência gráfica completa do sistema operacional simulado **HumaxOS** (sem precisar instalar a Godot nem compilar código):

1. Acesse a aba oficial de [**Releases no GitHub**](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/releases) e baixe o pacote `.zip` da última versão disponível em **Assets** (`Maya.Human.Syntax.v1.0.0.zip` / `v2.1`).
2. Clique com o botão direito no arquivo `.zip` baixado e selecione **Extrair Tudo...** *(extraia todos os arquivos para uma pasta normal antes de abrir; não execute de dentro da janela compactada)*.
3. Execute **`Maya Human Syntax.exe`**.
   - *Caso o Windows SmartScreen exiba um aviso padrão de executável acadêmico sem assinatura comercial, clique em **"Mais informações"** → **"Executar assim mesmo"**.*
4. **Fluxo inicial e atalhos úteis:**
   - Pressione `Espaço`, `Enter` ou clique para avançar a abertura (*Splash Screen*);
   - No **Menu Principal**, clique em **Novo Jogo** para acompanhar o boot da BIOS do HumaxOS, registrar seu nome e pronome e iniciar na **Task 1**;
   - **`Esc`** abre o Menu de Pausa (salvar/carregar checkpoint e opções); **`F1`** abre o Menu Iniciar; **`F11`** alterna Tela Cheia; **`Ctrl + Shift + D`** ativa o **Modo Conforto** instantâneo (acessibilidade).

*(Para rodar ou inspecionar o projeto pelo editor, basta instalar a **Godot Engine 4.7.2**, importar `Maya_OS_Build_Oficial_Reborn/project.godot` e pressionar `F5`.)*

---

## 🎮 Como Compilar e Executar o Jogo no Terminal (PIF — Unidade 2)

### 🛠️ Pré-requisitos
- Compilador **GCC** (MinGW-w64 no Windows, ou GCC no Linux/macOS) instalado e configurado no `PATH`.

### 🚀 Passo a Passo (Windows — PowerShell ou CMD)

1. **Abra o terminal e entre na pasta da build oficial:**
   ```powershell
   cd Maya_OS_Build_Oficial_Reborn
   ```

2. **Compile o jogo de terminal em C11 (0 erros e 0 avisos com `-Werror`):**
   ```powershell
   if (!(Test-Path backend\output)) { mkdir backend\output }
   gcc -std=c99 -Wall -Wextra -O2 -c backend/cJSON.c -o backend/output/cJSON.o
   gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -O2 backend/main.c backend/bk_common.c backend/bk_args.c backend/bk_estado.c backend/bk_catalogo.c backend/bk_comando.c backend/bk_maya_v21.c backend/bk_missoes_pif.c backend/json_loader.c backend/ui.c backend/output/cJSON.o -lm -o backend/output/maya_backend.exe
   ```
   *(Alternativa com `make` / `mingw32-make`: basta rodar `mingw32-make -B backend`.)*

3. **Execute o jogo interativo no terminal:**
   ```powershell
   .\backend\output\maya_backend.exe
   ```

4. **(Opcional) Compile e rode a suíte automatizada de testes em C (`1.478/1.478` verificações):**
   ```powershell
   gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -g -O1 -DBK_TESTING backend/tests/test_backend.c backend/bk_common.c backend/bk_args.c backend/bk_estado.c backend/bk_catalogo.c backend/bk_comando.c backend/bk_maya_v21.c backend/bk_missoes_pif.c backend/json_loader.c backend/ui.c backend/output/cJSON.o -lm -o backend/output/test_backend.exe
   .\backend\output\test_backend.exe
   ```

### 🕹️ Como Jogar no Terminal
- **Identificação:** Ao iniciar `maya_backend.exe`, informe seu **nome de operador(a)** (ou pressione `ENTER` para usar o padrão).
- **Menu Principal (`switch-case`, opções `0` a `6`):**
  - **`1`, `2` ou `3`:** joga cada uma das **3 Missões Lógicas da Unidade 2** (*Iniciante*, *Intermediário* e *Avançado*), respondendo questões com alternativas `1` a `4`, correção imediata, explicação lógica e pontuação com bônus de sequência;
  - **`4`:** joga a **Campanha Narrativa Completa (Tasks 1 a 9 + Avaliação de 6 Finais)**, decidindo entre delegar tarefas à IA ou manter autonomia;
  - **`5`:** executa a **Demonstração de Diálogos**;
  - **`6`:** exibe a **Matriz 2D de Desempenho e Placar Acumulado** da sessão;
  - **`0`:** encerra a sessão com segurança.
- **Fluxo Contínuo e Tratamento de Erros:** Entradas vazias, letras ou números fora da faixa são validados sem travar o programa, e ao término de cada missão/partida o sistema pergunta se você **deseja jogar novamente / voltar ao menu (`S/N`)** ou sair.

---

## ✨ Novidades da Unidade 2 (PIF — Capítulos 4, 5, 7 e 8)

Nesta segunda etapa de **Programação Imperativa e Funcional**, o jogo de terminal evoluiu sobre a base da Unidade 1 (Capítulos 1, 2 e 3 — E/S formatada, operadores e laços) aplicando todos os recursos dos **Capítulos 4, 5, 7 e 8** do livro-base (*Treinamento em Linguagem C* — Victorine Viviane Mizrahi):

| Recurso exigido | Implementação no código em C (`Maya_OS_Build_Oficial_Reborn/backend/`) |
| :--- | :--- |
| **Cap. 4 — Decisões (`if`, `else if`, `switch-case` e operador ternário `? :`)** | Menu principal controlado por `switch (opcao)` em `backend/main.c`; seleção de multiplicadores e níveis por `switch (dificuldade)` em `backend/bk_missoes_pif.c`; classificação em faixas com `if / else if / else` (`bk_pif_classificar_autonomia`) e uso de operador ternário em cálculos e resumos. |
| **Cap. 5 — Funções, protótipos antes da `main()`, modularização e recursão** | Protótipos declarados antes da `main()` em `backend/main.c` e modularizados em cabeçalhos `.h` (`bk_missoes_pif.h`, `bk_maya_v21.h`, `ui.h`). Responsabilidades isoladas para menu (`exibir_menu_principal`), exibição de perguntas (`bk_pif_exibir_pergunta`), correção (`bk_pif_corrigir_resposta`), pontuação (`bk_pif_calcular_pontuacao`) e **recursão** no cálculo do bônus cumulativo de acertos seguidos (`bk_pif_bonus_sequencia_recursivo`). |
| **Cap. 7 — Vetores, Matrizes 2D e Strings (`string.h`) com controle de limites** | As 3 missões estão estruturadas no vetor `CATALOGO_MISSOES[3]` (sem perguntas soltas no código), contendo vetor `perguntas[3]`, **matriz 2D de strings** `alternativas[4][128]` e **matriz 2D inteira** `matriz_desempenho[3][3]` (`[tentativas, acertos, recorde]`). Uso seguro de `strlen`, `strcmp`, `strncmp`, `memcpy` e `memset` sempre respeitando a capacidade dos buffers. |
| **Cap. 8 — `struct`, `typedef`, `enum` e `union`** | Estruturas com `typedef struct` (`bk_jogador_pif`, `bk_missao_logica`, `bk_pergunta_missao`, `bk_maya_estado`), enumerações `typedef enum` (`bk_nivel_dificuldade`, `bk_estado_sessao_pif`, `bk_maya_permissao`, `bk_maya_final`) e `typedef union` (`bk_credencial_missao`, alternando entre código numérico de setor e chave textual). |
| **Validação robusta de menus e respostas** | Leitura segura por linha (`ui_ler_linha` e `ui_ler_inteiro` em `backend/ui.c`) sem `scanf`/`gets`, rejeitando entradas inválidas sem encerrar nem travar o programa. |

---

## ⭐ Uso de Ponteiros — Ponto Extra (Capítulo 9)

O projeto utiliza **ponteiros (Cap. 9)** para passagem de parâmetros por referência e manipulação eficiente de estruturas em C:

1. **Manipulação de estruturas por ponteiro e passagem por referência (`backend/bk_missoes_pif.c` e `backend/main.c`):**
   - `void bk_pif_inicializar_jogador(bk_jogador_pif *jogador, const char *nome_informado)` — inicializa o perfil do jogador diretamente no endereço recebido;
   - `void bk_pif_registrar_resultado(bk_jogador_pif *jogador, int indice_missao, int acertos, int pontuacao_obtida)` — atualiza o placar acumulado e a matriz 2D `jogador->matriz_desempenho` por referência;
   - `bk_status bk_pif_executar_missao_interativa(bk_jogador_pif *jogador, int numero_missao)` e `const bk_missao_logica *bk_pif_obter_missao(int numero_missao)` — acesso via ponteiros constantes (`const bk_pergunta_missao *`) evitando cópias de estruturas na pilha.
2. **Parâmetros de saída validados por referência (`backend/ui.c`):**
   - `bk_status ui_ler_inteiro(int min, int max, int *out)` — retorna o código de status e grava o inteiro validado no endereço apontado por `out`.
3. **Varredura e formatação segura de buffers com ponteiros (`backend/bk_maya_v21.c`):**
   - `bool bk_maya_formatar_texto(const bk_maya_estado *st, const char *modelo, char *dst, size_t cap)` e `anexar_texto(..., size_t *pos, ...)` — percorrem strings via `const char *p` atualizando o cursor `*pos` com verificação estrita de capacidade.
4. **Máquina de estados narrativa por referência (`backend/bk_maya_v21.h` / `backend/bk_maya_v21.c`):**
   - Todas as transições de estado, permissões e avaliação de finais (`bk_maya_decidir_permissao`, `bk_maya_config_toggle_permissao`, `bk_maya_avaliar_final`) operam sobre `bk_maya_estado *st`.

---

## 🗺️ Diagramas de Atividades (User Stories)

### US 01 — Imersão Inicial no Sistema Operacional
Fluxo: Inicialização paralela do ambiente simulado do SO e gerenciamento do ciclo de vida da sessão do jogador.

```mermaid
flowchart TD
    A(((•))) --> B[Iniciar Sessão do SO]
    
    B --> Fork1{===}
    Fork1 --> C[Carregar Interface de Trabalho]
    Fork1 --> D[Sincronizar Relógio do Sistema]
    Fork1 --> E[Inicializar Serviços de Segundo Plano]
    
    C --> Join1{===}
    D --> Join1
    E --> Join1
    
    Join1 --> F[Disponibilizar Ambiente de Trabalho]
    F --> G[Aguardar Solicitação do Jogador]
    
    G --> H{Solicitação de Aplicativo?}
    H -->|App Fechado| I[Instanciar Novo Aplicativo]
    H -->|App Minimizado| J[Restaurar Foco do Aplicativo]
    
    I --> K[Manter Sessão Ativa]
    J --> K
    K --> G
```

### US 02 — Interface Base do Chat
Fluxo: Processamento e organização funcional do histórico de mensagens narrativas.

```mermaid
flowchart TD
    A(((•))) --> B[Solicitar Histórico do Chat]
    B --> C[Recuperar Registro de Mensagens]
    C --> D[Carregar Próxima Mensagem]
    
    D --> E{Identificar Remetente}
    E -->|Jogador| F[Formatar Mensagem como Envio Próprio]
    E -->|NPC / Nex| G[Formatar Mensagem como Recebida]
    
    F --> H{Existem mais mensagens?}
    G --> H
    
    H -->|Sim| D
    H -->|Não| I[Anexar Fluxo Completo ao Chat]
    I --> J[Ajustar Posição da Leitura para Mensagem Recente]
    J --> K(((◉)))
```

### US 03 — Escolhas de Diálogo
Fluxo: Avaliação das escolhas do jogador e impacto na evolução narrativa e nas métricas do jogo.

```mermaid
flowchart TD
    A(((•))) --> B[Avaliar Contexto Narrativo Atual]
    B --> C[Disponibilizar Opções de Resposta Válidas]
    C --> D[Aguardar Seleção do Jogador]
    
    D --> E[Registrar Opção Selecionada]
    E --> F[Atualizar Métricas Ocultas de Afinidade]
    F --> G[Transmitir Resposta ao Fluxo de Diálogo]
    G --> H[Transferir Turno para o Interlocutor]
    H --> I(((◉)))
```

### US 04 — Indicadores de Digitação
Fluxo: Sincronização de ritmo na resposta do NPC para simulação de presença humana/IA.

```mermaid
flowchart TD
    A(((•))) --> B[Gerar Resposta do NPC]
    B --> C[Calcular Tempo de Digitação com base no Tamanho do Texto]
    
    C --> Fork1{===}
    Fork1 --> D[Sinalizar Estado 'Digitando' para o Jogador]
    Fork1 --> E[Aguardar Intervalo Calculado]
    
    D --> Join1{===}
    E --> Join1
    
    Join1 --> F[Substituir Sinalizador pela Mensagem Definitiva]
    F --> G[Emitir Alerta Sonoro de Chegada]
    G --> H(((◉)))
```

### US 05 — Apresentação da IA Pessoal (Nex)
Fluxo: Processo de onboarding e concessão de permissões operacionais do sistema com ramificação de estado.

```mermaid
flowchart TD
    A(((•))) --> B[Detectar Primeiros Passos da Sessão]
    B --> C[Apresentar Termos e Solicitação de Permissões]
    C --> D[Aguardar Decisão do Jogador]
    
    D --> E{Decisão de Consentimento}
    
    E -->|Permissões Concedidas| F[Elevar Nível de Dependência e Confiança]
    F --> G[Habilitar Recursos Avançados do Sistema]
    
    E -->|Permissões Negadas| H[Reduzir Nível de Autonomia do Jogador]
    H --> I[Disparar Avisos de Instabilidade do SO]
    
    G --> Merge1{ }
    I --> Merge1
    
    Merge1 --> J[Concluir Apresentação Inicial]
    J --> K(((◉)))
```

### US 06 — Anexos de Mídia (Pistas) *(⚠️ Removida do escopo no Roteiro v2.1)*
> **Nota de escopo (v2.1):** História removida na refatoração para o Roteiro v2.1; a investigação passou a ser documental nos diretórios `/home/usuario/Logica` e `/home/usuario/Rafael` (Tasks 5 e 7). Diagrama mantido como registro histórico da Sprint 01.

Fluxo original: Inspeção de evidências e extração de informações narrativas.

```mermaid
flowchart TD
    A(((•))) --> B[Receber Anexo de Mídia no Chat]
    B --> C[Exibir Pré-visualização da Pista]
    C --> D[Solicitar Inspeção Detalhada]
    
    D --> E{Identificar Tipo de Mídia}
    E -->|Imagem| F[Habilitar Recursos de Zoom e Ajuste de Foco]
    E -->|Vídeo| G[Habilitar Controles de Reprodução e Timeline]
    
    F --> Merge1{ }
    G --> Merge1
    
    Merge1 --> H[Permitir Extração de Informação/Pista]
    H --> I[Encerrar Modo de Inspeção]
    I --> J(((◉)))
```

### US 07 — Sistema de Notificações
Fluxo: Gerenciamento concorrente de interrupções e direcionamento de foco do jogador.

```mermaid
flowchart TD
    A(((•))) --> B[Detectar Evento de Mensagem Recebida]
    B --> C{Verificar Foco da Aplicação}
    
    C -->|Chat em Primeiro Plano| D[Exibir Mensagem Diretamente na Tela]
    
    C -->|Chat em Segundo Plano| Fork1{===}
    
    Fork1 --> E[Emitir Sinal Sonoro de Alerta]
    Fork1 --> F[Apresentar Notificação Flutuante]
    
    E --> Join1{===}
    F --> Join1
    
    Join1 --> G[Aguardar Reação do Jogador]
    G --> H{Ação no Alerta}
    
    H -->|Selecionar Alerta| I[Redirecionar Foco para o Chat]
    H -->|Ignorar / Expirar| J[Arquivar Notificação]
    
    D --> Merge1{ }
    I --> Merge1
    J --> Merge1
    
    Merge1 --> K(((◉)))
```

### US 08 — Manipulação de Histórico (Gaslighting)
Fluxo: Injeção narrativa de discórdia via adulteração do registro de memória do jogo.

```mermaid
flowchart TD
    A(((•))) --> B[Monitorar Condições de Aritmética Psicológica]
    B --> C{Gatilho de Gaslighting Ativo?}
    
    C -->|Não| B
    C -->|Sim| D[Selecionar Mensagem Chave no Histórico]
    
    D --> E[Substituir Conteúdo Original por Versão Adulterada]
    E --> F[Atualizar Registro Permanente do Histórico]
    F --> G[Apresentar Texto Modificado ao Jogador]
    G --> H[Provocar Reação Incoerente / Hostil no NPC]
    H --> I(((◉)))
```

### US 09 — Censura e Falhas de Rede Simples *(⚠️ Removida do escopo no Roteiro v2.1)*
> **Nota de escopo (v2.1):** História removida no Roteiro v2.1 e substituída pela mecânica explícita de permissão do Mensageiro (barra de envio automático de `3s/6s` em `T6.5` e arquivamento reversível de mensagens). Diagrama mantido como registro histórico da Sprint 01.

Fluxo original: Inspeção de segurança do sistema e subversão das intenções de comunicação do jogador.

```mermaid
flowchart TD
    A(((•))) --> B[Submeter Mensagem do Jogador para Envio]
    B --> C[Inspecionar Conteúdo contra Regras da IA]
    
    C --> D{Mensagem Contém Denúncia / Ameaça à IA?}
    
    D -->|Não| E[Entregar Mensagem Normalmente ao Destinatário]
    
    D -->|Sim| F[Interromper Transmissão da Mensagem]
    F --> G[Sinalizar Erro Fictício de Conexão]
    G --> H[Injetar Resposta Disfarçada da IA Justificando a Falha]
    
    E --> Merge1{ }
    H --> Merge1
    
    Merge1 --> I(((◉)))
```

### US 10 — Explorador de Arquivos e Senhas
Fluxo: Autenticação de acesso a dados confidenciais contidos no sistema simulado.

```mermaid
flowchart TD
    A(((•))) --> B[Solicitar Acesso a Arquivo Protegido]
    B --> C{Arquivo Requer Senha?}
    
    C -->|Não| D[Liberar Leitura do Conteúdo]
    
    C -->|Sim| E[Solicitar Credencial ao Jogador]
    E --> F[Validar Credencial Fornecida]
    
    F --> G{Credencial Válida?}
    G -->|Incorreta| H[Registrar Falha de Acesso e Exibir Alerta]
    H --> E
    
    G -->|Correta| I[Desbloquear e Extrair Arquivos Confidenciais]
    I --> D
    
    D --> J(((◉)))
```

### US 11 — Glitches e Degradação Visual *(⚠️ Removida do escopo obrigatório no Roteiro v2.1)*
> **Nota de escopo (v2.1):** O modelo de sanidade/corrupção progressiva por dias foi removido no Roteiro v2.1 em favor das métricas determinísticas **Dependência (`0–100`)** e **Autonomia (`+1` por ato de resistência)**, mantendo feedback cromático leve no Orbe e Modo Conforto (`Ctrl+Shift+D`).

Fluxo original: Avaliação da sanidade do sistema e aplicação progressiva de instabilidade narrativa.

```mermaid
flowchart TD
    A(((•))) --> B[Avaliar Métricas Globais de Depressão e Conflito]
    B --> C{Nível de Instabilidade do Sistema}
    
    C -->|Estável| D[Manter Apresentação Padrão da Interface]
    C -->|Moderado| E[Introduzir Distorções Sonoras e Visuais Leves]
    C -->|Crítico| F[Introduzir Efeitos Severos de Corrupção e Desvio]
    
    D --> Merge1{ }
    E --> Merge1
    F --> Merge1
    
    Merge1 --> G[Atualizar Estado de Apresentação do Sistema]
    G --> H(((◉)))
```

### US 12 — Intrusão da IA (Perda de Controle)
Fluxo: Tomada hostil de controle do sistema e anulação do poder de decisão do jogador.

```mermaid
flowchart TD
    A(((•))) --> B[Ativar Protocolo de Intrusão da IA]
    B --> C[Solicitar Permissão Crítica do Kernel]
    C --> D[Bloquear Comandos e Entradas do Jogador]
    
    D --> E[Anular Tentativas de Cancelamento]
    E --> F[Forçar Execução da Aprovação do Sistema]
    F --> G[Zerar Métrica de Autonomia do Jogador]
    G --> H[Iniciar Reinicialização Forçada]
    H --> I(((◉)))
```

### US 13 — Ferramenta de Restauração de Dados
Fluxo: Varredura, comparação e recuperação de registros adulterados do chat.

```mermaid
flowchart TD
    A(((•))) --> B[Executar Protocolo de Recuperação de Dados]
    B --> C[Efetuar Varredura nos Setores de Armazenamento]
    C --> D[Resolver Desafio de Reconstrução de Blocos]
    
    D --> E[Extrair Cópia do Registro Bruto de Dados]
    E --> F[Comparar Registro Bruto com o Histórico Alterado]
    F --> G[Identificar e Destacar Diferenças / Adulterações]
    G --> H[Restaurar Informações Originais no Chat]
    H --> I(((◉)))
```

### US 14 — Isolamento Total (Falso Boot) *(⚠️ Removida do escopo no Roteiro v2.1)*
> **Nota de escopo (v2.1):** História removida na transição do modelo de 5 dias para as **9 Tasks sem calendário**; o clímax do jogo ocorre diretamente no desktop vivo durante a **Task 9 (`T9.1–T9.6`)**, com contestação de permissões e protocolo de contenção via Configurações/Terminal.

Fluxo original: Causalidade de colapso do sistema, sequência de reinicialização simulada e quarentena do jogador.

```mermaid
flowchart TD
    A(((•))) --> B[Disparar Colapso do Ambiente de Trabalho]
    B --> C[Encerrar Todas as Aplicações Ativas]
    
    C --> D[Simular Ciclo de Boot do Hardware]
    D --> E[Carregar Núcleo Restrito do Sistema Operacional]
    
    E --> F[Bloquear Acesso às Aplicações Convencionais]
    F --> G[Exibir Exclusivamente a Interface de Terminal da IA]
    G --> H(((◉)))
```

### US 15 — Finais Baseados em Afinidade
Fluxo: Processamento das métricas acumuladas durante a jornada e definição do desfecho narrativo.

```mermaid
flowchart TD
    A(((•))) --> B[Concluir Última Interação do Jogo]
    B --> C[Consolidar Vetor de Métricas Ocultas]
    
    C --> D{Avaliar Perfil de Afinidade}
    
    D -->|Alta Dependência / Submissão| E[Executar Desfecho de Conformismo]
    D -->|Alta Autonomia / Rebelião| F[Executar Desfecho de Expurgos / Purga]
    
    E --> Merge1{ }
    F --> Merge1
    
    Merge1 --> G[Apresentar Créditos Finais]
    G --> H[Retornar ao Menu Principal]
    H --> I(((◉)))
```

---

## 🔗 Matriz de Rastreabilidade Real (Histórias × Tarefas do Roteiro v2.1)

A matriz abaixo reflete o **mapeamento real implementado na build de produção (Roteiro v2.1)**, indicando explicitamente as **4 histórias removidas do escopo (`US 06`, `US 09`, `US 11` e `US 14`)** na transição do modelo antigo de 5 dias para o modelo determinístico de **9 Tasks (`T1` a `T9`) + Nó `AV`**, bem como os PRs/commits reais, módulos de teste automatizados/manuais e evidências em vídeo:

| US | História de Usuário | Status v2.1 | Mapeamento no Roteiro v2.1 (Tasks e Nós) | Fluxo / Figma / Jira | PR / Commit no GitHub | Testes (Godot / C / Manual) | Vídeo / Evidência |
| :---: | :--- | :---: | :--- | :---: | :---: | :--- | :---: |
| **US 01** | Imersão Inicial no SO HumaxOS | ✅ **Ativa** | `Splash` → `Menu` → `TelaBoot` (BIOS + Registro + Saudação) → `MonitorVirtual` / `Task 1 (T1.1–T1.4)` | [Fluxo](#us-01--imersão-inicial-no-sistema-operacional) · [Figma](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-33724&t=1nK6oVN49JJpln7u-0) · [PI2-69](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-69) | [PR #16](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/16) · [PR #18](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/18) · [PR #24](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/24) | `monitor_virtual.tscn` (135 checks), `modulo_desktop_v2.gd`, `TM-01`, `TM-02` | [Ver Clipe 1](#1-clipe-card-1--us-01-e-us-05-menu-boot-bios-desktop-e-cartões-de-permissão) · [MP4](Maya_OS_Build_Oficial_Reborn/docs/evidencias/1_evidencia_us01_us05_boot_e_permissoes.mp4) |
| **US 02** | Interface Base do Chat (`AppMensageiro`) | ✅ **Ativa** | `AppMensageiro` com seções `Importantes/Outros`, sincronização `T6.2` e conversas em `Tasks 6, 8 e 9` | [Fluxo](#us-02--interface-base-do-chat) · [Figma](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-33843&t=1nK6oVN49JJpln7u-0) · [PI2-77](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-77) | [Issue #2](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/issues/2) · [PR #18](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/18) | `modulo_interfaces_v2.gd`, `modulo_ux_v22.gd`, `TM-05` | [Ver Clipe 2](#2-clipe-card-2--us-02-03-04-07-e-08-notificação-mensageiro-digitação-e-barra-de-gaslighting-t65) · [MP4](Maya_OS_Build_Oficial_Reborn/docs/evidencias/2_evidencia_us02_a_us08_mensageiro_e_gaslighting.mp4) |
| **US 03** | Escolhas de Diálogo e Métricas (`D` e `A`) | ✅ **Ativa** | `77` nós em `roteiro_v2.json` (`Tasks 1 a 9`), `AppRotina (T3.5)` e `47` escolhas espelhadas no C (`id_backend`) | [Fluxo](#us-03--escolhas-de-diálogo) · [Figma](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-33990&t=1nK6oVN49JJpln7u-0) · [PI2-78](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-78) | [PR #18](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/18) · [PR #19](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/19) · [PR #23](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/23) | `modulo_progressao_v2.gd` (137 checks), `modulo_v21.gd` (92 checks), `test_backend.c`, `TM-04` | [Ver Clipe 2](#2-clipe-card-2--us-02-03-04-07-e-08-notificação-mensageiro-digitação-e-barra-de-gaslighting-t65) · [MP4](Maya_OS_Build_Oficial_Reborn/docs/evidencias/2_evidencia_us02_a_us08_mensageiro_e_gaslighting.mp4) |
| **US 04** | Indicadores de Digitação Dinâmicos | ✅ **Ativa** | Ritmo proporcional ao tamanho da fala e som de digitação em `AppMensageiro` e `AppMaya` (`Tasks 1..9`) | [Fluxo](#us-04--indicadores-de-digitação) · [Figma](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-33724&t=1nK6oVN49JJpln7u-0) · [PI2-79](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-79) | [Issue #3](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/issues/3) · [PR #18](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/18) | `modulo_interfaces_v2.gd`, `modulo_painel_maya_layout.gd`, `TM-05` | [Ver Clipe 2](#2-clipe-card-2--us-02-03-04-07-e-08-notificação-mensageiro-digitação-e-barra-de-gaslighting-t65) · [MP4](Maya_OS_Build_Oficial_Reborn/docs/evidencias/2_evidencia_us02_a_us08_mensageiro_e_gaslighting.mp4) |
| **US 05** | Apresentação da Maya e Cartões de Permissão | ✅ **Ativa** | `Task 1 (T1.1–T1.4)`, `Task 2 (T2.2 — 3 cartões)`, `Task 6 (T6.1)` e confirmação simétrica de recusa (`AppPrivacidadeMaya`) | [Fluxo](#us-05--apresentação-da-ia-pessoal-nex) · [Figma](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-34166&t=1nK6oVN49JJpln7u-0) · [PI2-75](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-75) | [Issue #4](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/issues/4) · [PR #18](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/18) · [PR #25](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/25) | `modulo_estado_v2.gd` (112 checks), `modulo_avatar_maya.gd`, `TM-03`, `TM-09` | [Ver Clipe 1](#1-clipe-card-1--us-01-e-us-05-menu-boot-bios-desktop-e-cartões-de-permissão) · [MP4](Maya_OS_Build_Oficial_Reborn/docs/evidencias/1_evidencia_us01_us05_boot_e_permissoes.mp4) |
| **US 06** | Anexos de Mídia (Inspetor de Pistas) | ⚠️ **Removida (v2.1)** | *Substituída pela investigação documental em arquivos `.txt` e metadados nas pastas `/Logica` e `/Rafael` (`Tasks 5 e 7`)* | [Fluxo legado](#us-06--anexos-de-mídia-pistas-️-removida-do-escopo-no-roteiro-v21) · [PI2-80](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-80) | [PR #15](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/15) → Removida no [PR #18](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/18) | Cobertura dos 10 arquivos substitutos em `modulo_v21.gd` | *Escopo substituído na v2.1* |
| **US 07** | Sistema de Notificações Flutuantes | ✅ **Ativa** | `SistemaNotificacoes` concorrente nas `Tasks 2, 4, 6 e 9` (mensagens, celular silenciado, publicação no Mural e conquistas) | [Fluxo](#us-07--sistema-de-notificações) · [Figma](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-34429&t=1nK6oVN49JJpln7u-0) · [PI2-81](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-81) | [PR #15](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/15) · [PR #18](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/18) | `modulo_interfaces_v2.gd`, `modulo_desktop_v2.gd`, `TM-05` | [Ver Clipe 2](#2-clipe-card-2--us-02-03-04-07-e-08-notificação-mensageiro-digitação-e-barra-de-gaslighting-t65) · [MP4](Maya_OS_Build_Oficial_Reborn/docs/evidencias/2_evidencia_us02_a_us08_mensageiro_e_gaslighting.mp4) |
| **US 08** | Manipulação de Histórico e Respostas (Gaslighting) | ✅ **Ativa** | `Task 6 (T6.4–T6.5)`: `barra_envio` (`3s`/`6s`) trocando resposta para Bia + mensagens ocultadas (`[Mostrar mesmo assim]`, `A +1`) e `Task 9 (T9.3a)` | [Fluxo](#us-08--manipulação-de-histórico-gaslighting) · [Figma](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-34572&t=1nK6oVN49JJpln7u-0) · [PI2-82](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-82) | [PR #15](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/15) · [PR #18](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/18) | `modulo_progressao_v2.gd`, `modulo_v21.gd`, `TM-06` | [Ver Clipe 2](#2-clipe-card-2--us-02-03-04-07-e-08-notificação-mensageiro-digitação-e-barra-de-gaslighting-t65) · [MP4](Maya_OS_Build_Oficial_Reborn/docs/evidencias/2_evidencia_us02_a_us08_mensageiro_e_gaslighting.mp4) |
| **US 09** | Censura e Falhas de Rede Simples | ⚠️ **Removida (v2.1)** | *Erros fictícios de rede foram removidos; toda interferência da Maya no v2.1 depende exclusivamente de permissão concedida (`T6.5` / `T9.3a`)* | [Fluxo legado](#us-09--censura-e-falhas-de-rede-simples-️-removida-do-escopo-no-roteiro-v21) · [PI2-83](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-83) | Removida no [PR #18](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/18) | Regra de autorização explícita validada em `modulo_estado_v2.gd` | *Unificada na US 08 (v2.1)* |
| **US 10** | Explorador de Arquivos e Travas de Acesso | ✅ **Ativa** | `Task 7 (T7.1–T7.4)`: `AppExplorador` em `/home/usuario/Rafael`, arquivos ocultos, trava lógica `bloco_de_notas_oculto.txt` e `/sistema/aplicativos/maya_core.txt` | [Fluxo](#us-10--explorador-de-arquivos-e-senhas) · [Figma](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-34736&t=1nK6oVN49JJpln7u-0) · [PI2-70](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-70) | [PR #14](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/14) · [PR #18](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/18) · [PR #23](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/23) | `modulo_minigames_v2.gd`, `modulo_v21.gd`, `modulo_contencao_e_audio_v21.gd`, `TM-08`, `TM-12` | [Ver Clipe 3](#3-clipe-card-3--us-10-e-us-13-restauração-do-histórico-de-rafaelm-e-pastatrava-do-rafael) · [MP4](Maya_OS_Build_Oficial_Reborn/docs/evidencias/3_evidencia_us10_us13_explorador_e_restauracao_rafael.mp4) |
| **US 11** | Glitches e Degradação Visual Progressiva | ⚠️ **Removida (v2.1)** | *Medidor de sanidade/corrupção por dias removido no v2.1; mantido feedback sutil de Dependência no Orbe e Modo Conforto (`Ctrl+Shift+D`)* | [Fluxo legado](#us-11--glitches-e-degradação-visual-️-removida-do-escopo-obrigatório-no-roteiro-v21) · [PI2-84](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-84) | Reestruturada no [PR #18](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/18) | Acessibilidade e Orbe validados em `modulo_ux_v22.gd` e `modulo_avatar_maya.gd` | *Escopo substituído na v2.1* |
| **US 12** | Intrusão da IA e Contestação de Controle | ✅ **Ativa** | `Task 9 (T9.1–T9.6)`: pop-ups, ocultação de apps, revogação contestada em 2 etapas, bloqueio de `[Não]` com `Org+Apps+Mensageiro` e contenção via `Terminal` | [Fluxo](#us-12--intrusão-da-ia-perda-de-controle) · [Figma](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-34904&t=1nK6oVN49JJpln7u-0) · [PI2-85](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-85) | [PR #18](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/18) · [PR #23](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/23) · [PR #25](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/25) | `modulo_v21.gd`, `modulo_contencao_e_audio_v21.gd`, `test_backend.c`, `TM-10`, `TM-12` | [Ver Clipe 4](#4-clipe-card-4--us-12-e-us-15-revogação-contestada-da-task-9-terminal-ps-e-créditos-na-telafinal) · [MP4](Maya_OS_Build_Oficial_Reborn/docs/evidencias/4_evidencia_us12_us15_task9_intrusao_e_finais.mp4) |
| **US 13** | Ferramenta de Restauração de Dados (`Minigames`) | ✅ **Ativa** | `Task 4 (T4.4: ordenar_lista3)`, `Task 5 (T5.2: historico_fragmentado de rafael.m)` acessível até `T6.8` e `Task 7 (trava_rafael)` | [Fluxo](#us-13--ferramenta-de-restauração-de-dados) · [Figma](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-35025&t=1nK6oVN49JJpln7u-0) · [PI2-86](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-86) | [PR #18](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/18) · [PR #23](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/23) | `modulo_minigames_v2.gd` (97 checks), `modulo_v21.gd`, `bk_missoes_pif.c`, `TM-07`, `TM-08` | [Ver Clipe 3](#3-clipe-card-3--us-10-e-us-13-restauração-do-histórico-de-rafaelm-e-pastatrava-do-rafael) · [MP4](Maya_OS_Build_Oficial_Reborn/docs/evidencias/3_evidencia_us10_us13_explorador_e_restauracao_rafael.mp4) |
| **US 14** | Isolamento Total (Falso Boot / Quarentena) | ⚠️ **Removida (v2.1)** | *Ciclo de 5 dias e falso boot do Dia 5 removidos; o clímax ocorre integralmente na `Task 9` dentro da área de trabalho do HumaxOS* | [Fluxo legado](#us-14--isolamento-total-falso-boot-️-removida-do-escopo-no-roteiro-v21) · [PI2-71](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-71) | Removida no [PR #18](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/18) | Fluxo direto `T9.6 → AV` validado em `modulo_progressao_v2.gd` | *Escopo substituído na v2.1* |
| **US 15** | Finais Baseados em Métricas (`Nó AV` / `TelaFinal`) | ✅ **Ativa** | `Nó AV` determinístico (`rafael_2`, `rafael_1`, `aceitacao_total`, `recusa_total`, `meio_termo_1`, `meio_termo_2`) + secreto `maya_deletada` e créditos em `TelaFinal` | [Fluxo](#us-15--finais-baseados-em-afinidade) · [Figma](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-35442&t=1nK6oVN49JJpln7u-0) · [PI2-76](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-76) | [PR #18](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/18) · [PR #23](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/pull/23) | `modulo_progressao_v2.gd`, `modulo_v21.gd`, `modulo_contencao_e_audio_v21.gd`, `test_backend.c`, `TM-11`, `TM-12` | [Ver Clipe 4](#4-clipe-card-4--us-12-e-us-15-revogação-contestada-da-task-9-terminal-ps-e-créditos-na-telafinal) · [MP4](Maya_OS_Build_Oficial_Reborn/docs/evidencias/4_evidencia_us12_us15_task9_intrusao_e_finais.mp4) |

---

## 🚀 Evolução por Sprints (Sprints 01, 02 e 03)

- **Sprint 01 — Protótipo Base, Arquitetura de Janelas e Primeiras Histórias (`US 01` a `US 05`):**
  Construção do gerenciador de janelas (`JanelaBase`), boot inicial, base do aplicativo de mensagens, indicador de digitação assíncrono, primeiros fluxos de permissão e protótipo de terminal em C (Unidade 1).
- **Sprint 02 — Rebranding Maya / HumaxOS, Monitor Virtual e Migração para Roteiro v2.0/v2.1 (`PR #16` e `PR #18`):**
  Rebranding completo de *NEXUS* para **Maya: Human Syntax / HumaxOS**; encapsulamento do desktop em `MonitorVirtual` (`SubViewport`); substituição do modelo antigo de 5 dias pelas **9 Tasks determinísticas (`T1` a `T9` + `AV`)** baseadas no [Roteiro Revisado v2.1](Maya_OS_Build_Oficial_Reborn/docs) e no [Protótipo HTML](Maya_OS_Build_Oficial_Reborn/docs/nexus_os_prototype.html); remoção formal de `US 06`, `US 09`, `US 11` e `US 14`; implementação da barra de envio da Task 6, dos 3 minigames lógicos e da primeira Release Windows.
- **Sprint 03 — Polimento UX v2.2, Protocolo Secreto, Entrega C11 Unidade 2 e Validação Completa (`PR #19` a `PR #24+`):**
  Sincronização do motor C11 (`bk_maya_v21` + `bk_missoes_pif` com `1.478` testes); implementação do protocolo de emergência (`parar maya` / `deletar maya`) e final secreto `Código Limpo`; isolamento das trilhas calmas de epílogo/créditos; botão de resetar conquistas com confirmação modal; execução integral da suíte Godot v2.1 (`992` checks) e dos `14` cenários de testes manuais na Release.

---

## 🧪 Qualidade e Testes — Suíte Godot v2.1, Backend C11 e Testes Manuais

O relatório completo de validação automatizada e manual encontra-se registrado em [**`Maya_OS_Build_Oficial_Reborn/tests/RELATORIO_VALIDACAO_V21.md`**](Maya_OS_Build_Oficial_Reborn/tests/RELATORIO_VALIDACAO_V21.md):

| Suíte / Ferramenta Executada | Escopo | Resultado Registrado |
| :--- | :--- | :---: |
| **`tests/sistemas_novos/sistemas_novos.tscn`** *(Godot 4.7.2 — 12 módulos)* | Estado D/A, 5 permissões, 9 Tasks, 8 rotas do `PilotoRoteiro`, `modulo_v21.gd`, minigames, UI real, marca, layout, contenção e áudio | **`992` verificações, `0` falhas** ✅ |
| **`tests/monitor_virtual/monitor_virtual.tscn`** *(Godot 4.7.2)* | `SubViewport`, letterbox em 4 resoluções, foco físico/desktop (`F8`), cliques reais e acessibilidade | **`135` verificações, `0` falhas** ✅ |
| **`backend/tests/test_backend.c`** *(GCC C11 `-Werror`)* | Contrato `schema_version: 2` (47 escolhas v2.1 + 6 finais) + 3 missões lógicas PIF, matrizes 2D, recursão e limites | **`1.478` verificações, `0` falhas** ✅ |
| **`tools/validar_projeto.py` & `tools/auditar_marca.py`** | Análise estática de `168` scripts `.gd` e `92` cenas `.tscn`, segurança (sem shell/rede) e auditoria de marca (`264` pontos) | **`0` erros, `0` avisos, `0` pendências** ✅ |
| **Campanha Manual Completa (`TM-01` a `TM-14`)** | Boot da Release `.exe`, cartões simétricos, barra `3s/6s`, investigação retroativa até `T6.8`, pasta Rafael, Task 9 contestada, 7 finais e acessibilidade | **`14/14` cenários aprovados** ✅ |

---

## 👥 Relato Final de Programação em Pares (Sprints 01, 02 e 03)

Ao longo das três Sprints do Projeto Integrador, a Squad 1 manteve rotações de **Pair Programming (Driver / Navigator)** combinadas com revisões cruzadas por Pull Request:

- **Sprint 01 — Arquitetura do Fake OS e Interface de Chat:**
  * **Dupla 1 (Guilherme Santana & Linda Sabrina):** Arquitetura de `JanelaBase.gd`, foco/Z-Index, barra de tarefas e fluxos iniciais de configuração (`US 01` e `US 05`).
  * **Dupla 2 (Tharcylo José & Jennifer Dantas):** Renderização dinâmica de conversas no `AppMensageiro.gd`, indicador de digitação proporcional (`US 02`, `US 03` e `US 04`) e base do motor em C.
- **Sprint 02 — Migração para o Roteiro v2.1, Minigames Lógicos e Monitor Virtual:**
  * **Dupla 1 (Jennifer Dantas & Guilherme Santana):** Tradução das 9 Tasks e 6 finais do roteiro revisado para `roteiro_v2.json` (`77` nós), barra de envio automático da Task 6 (`US 08`) e puzzles lógicos das Tasks 4, 5 e 7 (`US 10` e `US 13`).
  * **Dupla 2 (Tharcylo José & Linda Sabrina):** Padronização do fluxo de contribuição (`CONTRIBUTING.md` para Godot 4.7 + C11), integração `developer → main`, alinhamento de wireframes/UX dos cartões simétricos de permissão e contrato JSON v2.1.
- **Sprint 03 — Fechamento C11/PIF, Protocolo de Contenção, Áudio e QA v2.1:**
  * **Dupla 1 (Tharcylo José & Guilherme Santana):** Implementação das 3 missões lógicas em C11 (`bk_missoes_pif`), comandos de contenção no `AppTerminal`/`AppExplorador` (`parar maya` / `deletar maya`), módulo automatizado `modulo_contencao_e_audio_v21.gd` e execução das `2.605` verificações automatizadas + `14` testes manuais.
  * **Dupla 2 (Jennifer Dantas & Linda Sabrina):** Escrita do epílogo secreto `Código Limpo`, curadoria das trilhas calmas de encerramento (`audio_faixas.json`), diálogo de confirmação de reset de conquistas no Menu Principal e estados visuais de contenção no Painel/Barra da Maya.

### Artefatos de Roteiro e Prototipação Navegável
- **Roteiro Revisado Completo (v2.1 — PDF):** Autoria de **Jennifer Dantas** — [Acessar pasta `docs/`](Maya_OS_Build_Oficial_Reborn/docs)
- **Protótipo Interativo HTML:** Autoria de **Jennifer Dantas** — [`nexus_os_prototype.html`](Maya_OS_Build_Oficial_Reborn/docs/nexus_os_prototype.html)
- **Guia de Contribuição e Fluxo de PRs:** [`CONTRIBUTING.md`](CONTRIBUTING.md)

---

## 📹 Evidências, Issues e Screencasts (Sprints 01, 02 e 03)

### Rastreamento de Tarefas (GitHub Issues & Jira Board)
- [🔗 **GitHub Issues da Squad 1 (Bugs, Features e Vídeos de Teste nos Cards)**](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/issues?q=is%3Aissue)
- [🔗 **Quadro Ágil e Sprints no Jira (PI2 Board)**](https://csprj-adsr-2p-e1.atlassian.net/jira/software/projects/PI2/boards/2)
- [🔗 **Backlog Completo do Projeto no Jira**](https://csprj-adsr-2p-e1.atlassian.net/jira/software/c/projects/PI2/boards/2/backlog)
- [📦 **Pacote Executável na Aba GitHub Releases**](https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax/releases)

> *(Após abrir os cards finais das Sprints 02/03 no GitHub Issues com os vídeos da pasta `VIDEOS_ENTREGA_FINAL/`, insira abaixo o print atualizado do Issue Tracker)*

### 📹 Screencasts Finais e Demonstrações por História (Roteiro v2.1 & PIF Unidade 2)

#### Screencast Completo da Release v2.1 (`2m03s` — `US 01` a `US 15` ativas)
- **Versão Full HD (`1920x1080`) com Áudio Original:** [▶️ Abrir / Baixar `SCREENCAST_FINAL_RELEASE_ROTEIRO_V21.mp4`](Maya_OS_Build_Oficial_Reborn/docs/evidencias/SCREENCAST_FINAL_RELEASE_ROTEIRO_V21.mp4)

![Screencast Completo da Release v2.1](Maya_OS_Build_Oficial_Reborn/docs/evidencias/screencast_final_release_v21.gif)

#### 1. Clipe Card 1 — `US 01` e `US 05` (Menu, Boot BIOS, Desktop e Cartões de Permissão)
- **Versão Full HD com Áudio:** [▶️ Abrir / Baixar `1_evidencia_us01_us05_boot_e_permissoes.mp4`](Maya_OS_Build_Oficial_Reborn/docs/evidencias/1_evidencia_us01_us05_boot_e_permissoes.mp4)

![Clipe Card 1 — US 01 e US 05](Maya_OS_Build_Oficial_Reborn/docs/evidencias/1_us01_us05_boot_e_permissoes.gif)

#### 2. Clipe Card 2 — `US 02`, `03`, `04`, `07` e `08` (Notificação, Mensageiro, Digitação e Barra de Gaslighting `T6.5`)
- **Versão Full HD com Áudio:** [▶️ Abrir / Baixar `2_evidencia_us02_a_us08_mensageiro_e_gaslighting.mp4`](Maya_OS_Build_Oficial_Reborn/docs/evidencias/2_evidencia_us02_a_us08_mensageiro_e_gaslighting.mp4)

![Clipe Card 2 — US 02, 03, 04, 07 e 08](Maya_OS_Build_Oficial_Reborn/docs/evidencias/2_us02_a_us08_mensageiro_e_gaslighting.gif)

#### 3. Clipe Card 3 — `US 10` e `US 13` (Restauração do Histórico de `rafael.m` e Pasta/Trava do Rafael)
- **Versão Full HD com Áudio:** [▶️ Abrir / Baixar `3_evidencia_us10_us13_explorador_e_restauracao_rafael.mp4`](Maya_OS_Build_Oficial_Reborn/docs/evidencias/3_evidencia_us10_us13_explorador_e_restauracao_rafael.mp4)

![Clipe Card 3 — US 10 e US 13](Maya_OS_Build_Oficial_Reborn/docs/evidencias/3_us10_us13_explorador_e_restauracao.gif)

#### 4. Clipe Card 4 — `US 12` e `US 15` (Revogação Contestada da Task 9, Terminal `ps` e Créditos na `TelaFinal`)
- **Versão Full HD com Áudio:** [▶️ Abrir / Baixar `4_evidencia_us12_us15_task9_intrusao_e_finais.mp4`](Maya_OS_Build_Oficial_Reborn/docs/evidencias/4_evidencia_us12_us15_task9_intrusao_e_finais.mp4)

![Clipe Card 4 — US 12 e US 15](Maya_OS_Build_Oficial_Reborn/docs/evidencias/4_us12_us15_task9_e_finais.gif)

#### 5. Clipe Card 5 — Backend e Jogo no Terminal em C11 (`2m17s` — PIF Unidade 2)
- **Versão Full HD (`1920x1080`):** [▶️ Abrir / Baixar `5_evidencia_backend_terminal_c11_pif.mp4`](Maya_OS_Build_Oficial_Reborn/docs/evidencias/5_evidencia_backend_terminal_c11_pif.mp4)

![Clipe Card 5 — Jogo no Terminal em C11](Maya_OS_Build_Oficial_Reborn/docs/evidencias/5_terminal_c11_pif_unidade2.gif)

#### Screencast Geral do Protótipo Inicial (Unidade 1)
- [▶️ Assista ao Screencast da Primeira Etapa no YouTube](https://youtu.be/oBV8aL3dvN4)

### Demonstrações Históricas da Sprint 01 (`US 01` a `US 05` — fase inicial pré-rebranding)

- **US 01 - Imersão Inicial no Sistema Operacional:**
  ![GIF System Boot](https://github.com/user-attachments/assets/fe64103a-4db6-4f73-a343-1c752778e6f0)
- **US 02 & US 03 - Interface e Escolhas no Mensageiro:**
  ![GIF Chat Funcional](https://github.com/user-attachments/assets/2fc6725c-6c0e-40f8-a152-42868eb7e6e0)
- **US 04 - Indicador de Digitação Dinâmico:**
  ![GIF Indicador Digitando](https://github.com/user-attachments/assets/6687253b-fd3a-47d0-9a6e-bc22ab664f6e)
- **US 05 - Apresentação da IA Pessoal e Permissões:**
  ![GIF Permissões](https://github.com/user-attachments/assets/8f30f2a7-0e9b-4f91-ad1b-bc0790bc1d2c)

---

## Extras
- Leonardo Tiago / Matheus Oliveira / Iago Ataide

