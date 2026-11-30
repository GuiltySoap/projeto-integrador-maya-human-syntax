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

### US 06 — Anexos de Mídia (Pistas)
Fluxo: Inspeção de evidências e extração de informações narrativas.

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

### US 09 — Censura e Falhas de Rede Simples
Fluxo: Inspeção de segurança do sistema e subversão das intenções de comunicação do jogador.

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

### US 11 — Glitches e Degradação Visual
Fluxo: Avaliação da sanidade do sistema e aplicação progressiva de instabilidade narrativa.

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

### US 14 — Isolamento Total (Falso Boot)
Fluxo: Causalidade de colapso do sistema, sequência de reinicialização simulada e quarentena do jogador.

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

## 🔗 Matriz de Rastreabilidade

| Código | História de Usuário | Diagrama Mermaid | Protótipo Figma | Issue Jira | Branch GitHub |
| :---: | :--- | :---: | :---: | :---: | :---: |
| **US 01** | Imersão Inicial no SO | [Ver Fluxo](#us-01--imersão-inicial-no-sistema-operacional) | [Ver Tela](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-33724&t=1nK6oVN49JJpln7u-0) | [PI2-69](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-69) | `feature/PI2-69-imersao-so` |
| **US 02** | Interface Base do Chat | [Ver Fluxo](#us-02--interface-base-do-chat) | [Ver Tela](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-33843&t=1nK6oVN49JJpln7u-0) | [PI2-77](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-77) | `feature/PI2-77-chat-base` |
| **US 03** | Escolhas de Diálogo | [Ver Fluxo](#us-03--escolhas-de-diálogo) | [Ver Tela](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-33990&t=1nK6oVN49JJpln7u-0) | [PI2-78](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-78) | `feature/PI2-78-escolhas-dialogo` |
| **US 04** | Indicadores de Digitação | [Ver Fluxo](#us-04--indicadores-de-digitação) | [Ver Tela](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-33724&t=1nK6oVN49JJpln7u-0) | [PI2-79](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-79) | `feature/PI2-79-indicador-digitacao` |
| **US 05** | Apresentação da IA (Nex) | [Ver Fluxo](#us-05--apresentação-da-ia-pessoal-nex) | [Ver Tela](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-34166&t=1nK6oVN49JJpln7u-0) | [PI2-75](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-75) | `feature/PI2-75-onboarding-nex` |
| **US 06** | Anexos de Mídia (Pistas) | [Ver Fluxo](#us-06--anexos-de-mídia-pistas) | [Ver Tela](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-34288&t=1nK6oVN49JJpln7u-0) | [PI2-80](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-80) | `feature/PI2-80-inspetor-midia` |
| **US 07** | Sistema de Notificações | [Ver Fluxo](#us-07--sistema-de-notificações) | [Ver Tela](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-34429&t=1nK6oVN49JJpln7u-0) | [PI2-81](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-81) | `feature/PI2-81-notificacoes` |
| **US 08** | Manipulação do Histórico | [Ver Fluxo](#us-08--manipulação-de-histórico-gaslighting) | [Ver Tela](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-34572&t=1nK6oVN49JJpln7u-0) | [PI2-82](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-82) | `feature/PI2-82-gaslighting` |
| **US 09** | Censura e Falhas de Rede | [Ver Fluxo](#us-09--censura-e-falhas-de-rede-simples) | [Ver Tela](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-34572&t=1nK6oVN49JJpln7u-0) | [PI2-83](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-83) | `feature/PI2-83-censura-rede` |
| **US 10** | Explorador e Senhas | [Ver Fluxo](#us-10--explorador-de-arquivos-e-senhas) | [Ver Tela](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-34736&t=1nK6oVN49JJpln7u-0) | [PI2-70](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-70) | `feature/PI2-70-cofre-arquivos` |
| **US 11** | Glitches e Degradação | [Ver Fluxo](#us-11--glitches-e-degradação-visual) | [Ver Tela](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-34904&t=1nK6oVN49JJpln7u-0) | [PI2-84](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-84) | `feature/PI2-84-degradacao-glitch` |
| **US 12** | Intrusão da IA (Takeover) | [Ver Fluxo](#us-12--intrusão-da-ia-perda-de-controle) | [Ver Tela](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-34904&t=1nK6oVN49JJpln7u-0) | [PI2-85](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-85) | `feature/PI2-85-intrusao-kernel` |
| **US 13** | Restauração de Dados | [Ver Fluxo](#us-13--ferramenta-de-restauração-de-dados) | [Ver Tela](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-35025&t=1nK6oVN49JJpln7u-0) | [PI2-86](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-86) | `feature/PI2-86-restauracao-dados` |
| **US 14** | Isolamento Total | [Ver Fluxo](#us-14--isolamento-total-falso-boot) | [Ver Tela](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-35313&t=1nK6oVN49JJpln7u-0) | [PI2-71](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-71) | `feature/PI2-71-quarentena-terminal` |
| **US 15** | Finais por Afinidade | [Ver Fluxo](#us-15--finais-baseados-em-afinidade) | [Ver Tela](https://www.figma.com/design/Db0TGjUzKTemRDYWI3GL9Z/NexusOS-Sketchs---Hist%25C3%25B3rias-de-Usu%25C3%25A1rio?node-id=46-35442&t=1nK6oVN49JJpln7u-0) | [PI2-76](https://csprj-adsr-2p-e1.atlassian.net/browse/PI2-76) | `feature/PI2-76-finais-metricas` |

---

## 👥 Relato de Colaboração (Pair Programming)

Durante a Sprint 01, a equipe aplicou a prática de **Pair Programming (Driver / Navigator)** para o desenvolvimento do ecossistema do Fake OS:

- **Dupla 1 (Frontend & Sistema Base):**
  * **Integrantes:** Guilherme Santana e Linda Sabrina
  * **Foco:** Arquitetura do `JanelaBase.gd`, controle de foco/Z-Index e desenvolvimento do Dark Pattern de fuga de cursor no `AppConfig.gd` (US 01 e US 05).

- **Dupla 2 (Interface de Comunicação & Fluxo):**
  * **Integrantes:** Tharcylo José e Jennifer Dantas
  * **Foco:** Renderização do histórico de mensagens no `AppMensageiro.gd`, tratamento de layout dinâmico e implementação do indicador de digitação assíncrono (US 02, US 03 e US 04).

- **Roteiro e Narrativa:**
  * **Autora:** Jennifer Dantas
  * **Foco:** Escrita do roteiro completo do jogo (história, personagens, diálogos e finais).
  * **Arquivo:** [Roteiro MAYA v2.1 (PDF) na pasta docs](Maya_OS_Build_Oficial_Reborn/docs)

- **Protótipo Interativo (HTML):**
  * **Autora:** Jennifer Dantas
  * **Foco:** Protótipo navegável do sistema operacional fictício, com os 5 dias da narrativa e os principais apps e mecânicas. Criado quando a IA ainda se chamava NEXUS, antes do rebranding para Maya.
  * **Arquivo:** [nexus_os_prototype.html](Maya_OS_Build_Oficial_Reborn/docs/nexus_os_prototype.html)

- **Documentação Técnica e Artefatos Complementares do Projeto Integrador:**
  * **Guia de Contribuição e Padrões da Equipe:** [CONTRIBUTING.md](CONTRIBUTING.md)
  * **Relatório Técnico e Suíte de Testes do Backend C:** [RELATORIO_TESTES_E_ALTERACOES.md](Maya_OS_Build_Oficial_Reborn/backend/RELATORIO_TESTES_E_ALTERACOES.md)
  * **Especificação do Roteiro Revisado v2.1 (9 Tasks e Finais):** [18_roteiro_v2.md](Maya_OS_Build_Oficial_Reborn/docs/18_roteiro_v2.md)
  * **Arquitetura de Interface e UX v2.2 (Godot 4 / HumaxOS):** [19_ux_v22.md](Maya_OS_Build_Oficial_Reborn/docs/19_ux_v22.md) e [README da Build Oficial](Maya_OS_Build_Oficial_Reborn/README.md)
---

## 📹 Evidências e Screencasts (Unidade 1 & Unidade 2)

### Quadro de Tarefas e Backlog (Jira)
- [🔗 Acesse o Quadro de Tarefas da Sprint 01 (Jira)](https://csprj-adsr-2p-e1.atlassian.net/jira/software/projects/PI2/boards/2?filter=&groupBy=subtask&atlOrigin=eyJpIjoiNDc1N2ZkMzg2MjE2NGUwZjhiNzA3MWM3OTJkZWE3YjgiLCJwIjoiaiJ9)
- [🔗 Acesse o Backlog do Projeto (Jira)](https://csprj-adsr-2p-e1.atlassian.net/jira/software/c/projects/PI2/boards/2/backlog?atlOrigin=eyJpIjoiMzkzNzczMGEyYWVjNGI3NmI4Yjg1YjlhOGU2NGU1Y2EiLCJwIjoiaiJ9)

### 📹 Demonstração das Funcionalidades (Screencasts)

- **Screencast da Unidade 2 — Jogo no Terminal em C (2 a 3 min: menu, tratamento de erros e missões):**
  *(Link do vídeo da Unidade 2 a ser anexado na entrega / README após gravação pela equipe)*

- **US 01 - Imersão Inicial no Sistema Operacional:**
  ![GIF System Boot](https://github.com/user-attachments/assets/fe64103a-4db6-4f73-a343-1c752778e6f0)

- **US 02 & US 03 - Interface e Escolhas no NEXUS Messenger:**
  ![GIF Chat Funcional](https://github.com/user-attachments/assets/2fc6725c-6c0e-40f8-a152-42868eb7e6e0)

- **US 04 - Indicador de Digitação Dinâmico:**
  ![GIF Indicador Digitando](https://github.com/user-attachments/assets/6687253b-fd3a-47d0-9a6e-bc22ab664f6e)

- **US 05 - Apresentação da IA Pessoal (Nex & Dark Patterns):**
  ![GIF Permissões Nex](https://github.com/user-attachments/assets/8f30f2a7-0e9b-4f91-ad1b-bc0790bc1d2c)

- **Screencast Geral do Protótipo:**
  [▶️ Assista ao Screencast Completo no YouTube](https://youtu.be/oBV8aL3dvN4)

---

## Extras
- Leonardo Tiago / Matheus Oliveira / Iago Ataide

