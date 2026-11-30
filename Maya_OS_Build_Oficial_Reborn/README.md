# Maya: Human Syntax — Build Oficial (HumaxOS + Backend C11)

Diretório principal do projeto **Maya: Human Syntax** (**Squad 1 — CESAR School**), reunindo a interface gráfica do sistema operacional simulado **HumaxOS** em **Godot 4.7** e o jogo/motor de terminal em **C11 (`backend/`)**.

Para instruções completas de compilação no terminal, novidades da Unidade 2 de PIF, diagramas de atividades e matriz de rastreabilidade, consulte o [README.md](../README.md) na raiz do repositório.

## Como abrir a interface gráfica (Godot 4.7)

1. Abra esta pasta (`Maya_OS_Build_Oficial_Reborn`) no **Godot Engine 4.7** e aguarde a importação inicial de recursos.
2. Pressione **F5** para iniciar pela **Splash Screen** -> **Menu Principal** (**Novo Jogo**, **Carregar**, **Conquistas**, **Opções**, **Créditos**).
3. Atalhos principais durante a sessão: `F1` abre o Menu Iniciar, `F11` alterna tela cheia, `Esc` abre o Menu de Pausa e `Ctrl+Shift+D` alterna o modo conforto.

## Estrutura de pastas

```text
Maya_OS_Build_Oficial_Reborn/
├── backend/       # Jogo de terminal e backend em C11 (PIF — Unidade 2) + suíte de testes
├── core/          # Autoloads globais, utilitários e dados JSON da narrativa e VFS
├── features/      # Splash, Menu Principal, Shell do HumaxOS, Apps, Minigames e Finais
├── shared/        # Temas, componentes base de UI e assets de áudio, ícones e texturas
├── docs/          # Roteiro revisado v2.1 (PDF) e protótipo interativo HTML
├── tests/         # Cenas e scripts automatizados de validação do motor
└── Makefile       # Alvos de compilação e verificação do backend em C11
```
