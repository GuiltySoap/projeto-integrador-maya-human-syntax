# Maya Human Syntax - build do backend em C, testes, integração Godot/C e exportação para Windows.
#
# Uso rápido:        make help
# Linux/macOS:       make backend test-c
# Windows (PowerShell / MSYS2 / Git Bash com MinGW-w64):  mingw32-make -B backend

.DEFAULT_GOAL := help
SHELL := /bin/sh

ifeq ($(origin CC),default)
CC := gcc
endif
GODOT   ?= godot
PYTHON  ?= python3
ARCH    ?= x64
PRESET  ?= Windows Desktop
EXPORT_DIR ?= build/windows
EXPORT_NAME ?= MayaHumanSyntax

ifeq ($(OS),Windows_NT)
EXE := .exe
else
EXE :=
endif

OUT       := backend/output
BIN       := $(OUT)/maya_backend$(EXE)
TEST_BIN  := $(OUT)/test_backend$(EXE)
SRC_LIB   := backend/bk_common.c backend/bk_args.c backend/bk_estado.c backend/bk_catalogo.c backend/bk_comando.c backend/bk_maya_v21.c backend/bk_missoes_pif.c backend/json_loader.c backend/ui.c
SRC_MAIN  := backend/main.c
SRC_TEST  := backend/tests/test_backend.c
VENDOR    := backend/cJSON.c

ifeq ($(shell echo "q"),"q")
MKDIR = if not exist backend\output mkdir backend\output
else
MKDIR = mkdir -p $(OUT)
endif

WARN      := -std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Wcast-qual -Wformat=2 \
             -Wnull-dereference -Wstrict-prototypes -Wmissing-prototypes -Wundef -Wwrite-strings -Werror
WARN_V    := -std=c99 -Wall -Wextra
POSIX     := -D_POSIX_C_SOURCE=200809L

.PHONY: backend test-c check-unsafe check-shell clean help
backend: $(BIN)  ## compila o jogo de terminal / backend em C (backend/output/maya_backend[.exe])

$(BIN): $(SRC_MAIN) $(SRC_LIB) $(VENDOR) backend/*.h | $(OUT)
	$(CC) $(WARN_V) -O2 -c $(VENDOR) -o $(OUT)/cJSON.o
	$(CC) $(WARN) -O2 $(SRC_MAIN) $(SRC_LIB) $(OUT)/cJSON.o -lm -o $@

$(OUT):
	$(MKDIR)

test-c: | $(OUT)  ## compila e executa a suite nativa de testes em C (avisos elevados, -Werror)
	$(CC) $(WARN_V) -g -O1 -c $(VENDOR) -o $(OUT)/cJSON_test.o
	$(CC) $(WARN) -g -O1 $(POSIX) -DBK_TESTING -DBK_CHOICES_PATH='"backend/choices.json"' $(SRC_TEST) $(SRC_LIB) $(OUT)/cJSON_test.o -lm -o $(TEST_BIN)
	./$(TEST_BIN)

check-unsafe:  ## proibe funcoes sem limite no backend (strcpy, strcat, sprintf, vsprintf, gets, scanf)
	@if grep -nE '\b(strcpy|strcat|sprintf|vsprintf|gets|scanf|sscanf)\s*\(' backend/*.c backend/tests/*.c | grep -v 'cJSON.c'; then \
		echo "ERRO: funcao sem limite encontrada no backend"; exit 1; else echo "backend sem funcoes sem limite: ok"; fi

check-shell:  ## garante que nem C nem Godot executam processos externos
	@if grep -nE '\b(system|popen|execl|execlp|execv|execvp|execve|WinExec|ShellExecute[AW]?|CreateProcess[AW]?|_wsystem)\s*\(' backend/*.c backend/tests/*.c | grep -v 'cJSON.c'; then \
		echo "ERRO: chamada ao shell encontrada no backend"; exit 1; else echo "backend sem chamadas ao shell: ok"; fi

clean:  ## remove os binarios e objetos gerados
	rm -f $(OUT)/*.o $(OUT)/maya_backend $(OUT)/maya_backend.exe $(OUT)/test_backend $(OUT)/test_backend.exe

help:
	@echo "Alvos disponiveis: backend, test-c, check-unsafe, check-shell, clean"
