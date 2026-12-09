# Como Contribuir com o Maya: Human Syntax

Obrigado por contribuir com o projeto! Este guia explica como configurar o ambiente do zero, rodar o jogo de terminal em C e a interface gráfica na Godot, organizar branches e enviar Pull Requests para o `main`.

A regra central é simples: **mudanças pequenas, rastreáveis a uma issue/história, testadas e revisadas antes do merge.**

---

## 1. Configuração do Ambiente

### Pré-requisitos
* **Git** (2.30+)
* **GCC / MinGW-w64** (+ `make` ou `mingw32-make` opcional) para compilar e testar o jogo no terminal em C11
* **Godot Engine 4.7** para rodar, editar e testar a simulação gráfica do HumaxOS

### Passo a passo

1. **Clone o repositório e entre na pasta da build:**
   ```powershell
   git clone https://github.com/GuiltySoap/projeto-integrador-maya-human-syntax.git
   cd projeto-integrador-maya-human-syntax/Maya_OS_Build_Oficial_Reborn
   ```

2. **Compilar e jogar no Terminal (C11 — PIF Unidade 2):**
   ```powershell
   if (!(Test-Path backend\output)) { mkdir backend\output }
   gcc -std=c99 -Wall -Wextra -O2 -c backend/cJSON.c -o backend/output/cJSON.o
   gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -O2 backend/main.c backend/bk_common.c backend/bk_args.c backend/bk_estado.c backend/bk_catalogo.c backend/bk_comando.c backend/bk_maya_v21.c backend/bk_missoes_pif.c backend/json_loader.c backend/ui.c backend/output/cJSON.o -lm -o backend/output/maya_backend.exe
   .\backend\output\maya_backend.exe
   ```

3. **Rodar a suíte nativa de testes em C:**
   ```powershell
   gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -g -O1 -DBK_TESTING backend/tests/test_backend.c backend/bk_common.c backend/bk_args.c backend/bk_estado.c backend/bk_catalogo.c backend/bk_comando.c backend/bk_maya_v21.c backend/bk_missoes_pif.c backend/json_loader.c backend/ui.c backend/output/cJSON.o -lm -o backend/output/test_backend.exe
   .\backend\output\test_backend.exe
   ```

4. **Executar a interface gráfica (Godot 4.7):**
   * Abra a Godot 4.7, clique em **Importar** e selecione `Maya_OS_Build_Oficial_Reborn/project.godot`.
   * Pressione **F5** para jogar ou abra `tests/sistemas_novos/sistemas_novos.tscn` e pressione **F6** para rodar as **953 verificações** automatizadas.

---

## 2. Fluxo de Trabalho (GitHub Flow)

| Branch | Papel | Origem | Destino |
| :--- | :--- | :--- | :--- |
| `main` | Sempre estável, compilável e jogável. | — | — |
| `<tipo>/<area>-<descricao>` | Mudança isolada ligada a uma US ou tarefa. | `main` | `main` (via PR) |

* **Sem push direto no `main`**: toda alteração entra via Pull Request revisado.
* Sempre atualize sua branch antes de abrir PR: `git pull --rebase origin main`.

---

## 3. Padrão de Commits (Conventional Commits)

```text
tipo(escopo): descrição curta no imperativo
```

Tipos aceitos: `feat`, `fix`, `test`, `refactor`, `docs`, `build`.

---

## 4. Regras Técnicas Obrigatórias

* **Sem funções inseguras ou chamadas ao shell:** o código C nunca usa `strcpy`, `strcat`, `sprintf`, `gets`, `scanf`, `system` ou `popen`; o código Godot nunca usa `OS.execute` ou `OS.shell_open`.
* **Compilação limpa:** qualquer alteração em `backend/` deve compilar com `0 erros` e `0 avisos` sob `-Werror` e passar em `test_backend.exe`.
